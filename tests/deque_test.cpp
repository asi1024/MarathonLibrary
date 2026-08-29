#include <gtest/gtest.h>

// containers.h relies on the prelude of main.cpp for the standard headers.
#include <array>
#include <cassert>
#include <cstdint>
#include <deque>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "snippets/containers.h"

namespace {

TEST(DequeTest, IsEmptyAfterConstruction) {
  Deque<int, 4> deque;
  EXPECT_TRUE(deque.empty());
  EXPECT_FALSE(deque.full());
  EXPECT_EQ(deque.size(), 0);
}

TEST(DequeTest, PopsInPushOrder) {
  Deque<int, 4> deque;
  deque.push_back(10);
  deque.push_back(20);
  deque.push_back(30);
  EXPECT_EQ(deque.pop_front(), 10);
  EXPECT_EQ(deque.pop_front(), 20);
  EXPECT_EQ(deque.pop_front(), 30);
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, TracksSizeAcrossPushAndPop) {
  Deque<int, 4> deque;
  for (int i = 0; i < 4; i++) {
    EXPECT_EQ(deque.size(), i);
    EXPECT_FALSE(deque.full());
    deque.push_back(i);
  }
  EXPECT_EQ(deque.size(), 4);
  EXPECT_TRUE(deque.full());
  EXPECT_FALSE(deque.empty());

  for (int i = 0; i < 4; i++) {
    EXPECT_EQ(deque.pop_front(), i);
    EXPECT_FALSE(deque.full());
    EXPECT_EQ(deque.size(), 3 - i);
  }
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, ExposesFrontAndBack) {
  Deque<int, 4> deque;
  deque.push_back(10);
  EXPECT_EQ(deque.front(), 10);
  EXPECT_EQ(deque.back(), 10);

  deque.push_back(20);
  EXPECT_EQ(deque.front(), 10);
  EXPECT_EQ(deque.back(), 20);

  deque.pop_front();
  EXPECT_EQ(deque.front(), 20);
  EXPECT_EQ(deque.back(), 20);
}

TEST(DequeTest, WrapsAroundTheEndOfTheBuffer) {
  Deque<int, 4> deque;
  for (int i = 0; i < 4; i++) deque.push_back(i);
  ASSERT_TRUE(deque.full());

  // Draining two and pushing two more wraps the live range past the end.
  EXPECT_EQ(deque.pop_front(), 0);
  EXPECT_EQ(deque.pop_front(), 1);
  deque.push_back(4);
  deque.push_back(5);
  ASSERT_TRUE(deque.full());
  EXPECT_GT((deque.h & deque.MASK) + deque.size(), 4u)
      << "the test means to exercise a wrapped layout";

  EXPECT_EQ(deque.front(), 2);
  EXPECT_EQ(deque.back(), 5);
  EXPECT_EQ(deque.pop_front(), 2);
  EXPECT_EQ(deque.pop_front(), 3);
  EXPECT_EQ(deque.pop_front(), 4);
  EXPECT_EQ(deque.pop_front(), 5);
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, BackReadsTheLastSlotWhenTailWrappedToZero) {
  Deque<int, 4> deque;
  for (int i = 0; i < 4; i++) deque.push_back(i);
  ASSERT_EQ(deque.t & deque.MASK, 0u) << "t must have wrapped for this test to mean anything";
  EXPECT_EQ(deque.back(), 3);
}

TEST(DequeTest, SurvivesManyLapsAroundTheBuffer) {
  Deque<int, 4> deque;
  deque.push_back(-1);  // keeps one element resident so h and t drift apart
  for (int i = 0; i < 100; i++) {
    deque.push_back(i);
    EXPECT_EQ(deque.size(), 2);
    EXPECT_EQ(deque.front(), i - 1);
    EXPECT_EQ(deque.back(), i);
    EXPECT_EQ(deque.pop_front(), i - 1);
  }
  EXPECT_EQ(deque.pop_front(), 99);
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, ClearEmptiesTheQueue) {
  Deque<int, 4> deque;
  deque.push_back(1);
  deque.push_back(2);
  deque.clear();

  EXPECT_TRUE(deque.empty());
  EXPECT_EQ(deque.size(), 0);
  EXPECT_FALSE(deque.full());

  deque.push_back(7);
  EXPECT_EQ(deque.front(), 7);
  EXPECT_EQ(deque.pop_front(), 7);
}

TEST(DequeTest, ClearWorksFromAWrappedLayout) {
  Deque<int, 4> deque;
  for (int i = 0; i < 4; i++) deque.push_back(i);
  deque.pop_front();
  deque.pop_front();
  deque.push_back(4);
  ASSERT_NE(deque.h & deque.MASK, 0u);

  deque.clear();
  EXPECT_TRUE(deque.empty());
  for (int i = 0; i < 4; i++) deque.push_back(i);
  EXPECT_TRUE(deque.full());
  for (int i = 0; i < 4; i++) EXPECT_EQ(deque.pop_front(), i);
}

TEST(DequeTest, HandlesACapacityOfOne) {
  Deque<int, 1> deque;
  EXPECT_TRUE(deque.empty());

  deque.push_back(42);
  EXPECT_TRUE(deque.full());
  EXPECT_EQ(deque.front(), 42);
  EXPECT_EQ(deque.back(), 42);
  EXPECT_EQ(deque.pop_front(), 42);
  EXPECT_TRUE(deque.empty());

  deque.push_back(43);
  EXPECT_EQ(deque.pop_front(), 43);
}

TEST(DequeTest, HandlesACapacityOfTwo) {
  Deque<int, 2> deque;
  for (int lap = 0; lap < 10; lap++) {
    for (int i = 0; i < 2; i++) deque.push_back(lap * 2 + i);
    ASSERT_TRUE(deque.full());
    for (int i = 0; i < 2; i++) EXPECT_EQ(deque.pop_front(), lap * 2 + i);
    ASSERT_TRUE(deque.empty());
  }
}

TEST(DequeTest, StaysCorrectWhenTheCountersWrapPastUint32Max) {
  // h and t only ever grow, so they eventually wrap. CAPACITY dividing 2^32 is
  // what keeps the masked indices continuous across that wrap.
  Deque<int, 4> deque;
  deque.h = deque.t = UINT32_MAX - 1;

  deque.push_back(1);
  deque.push_back(2);  // t goes UINT32_MAX -> 0
  ASSERT_EQ(deque.t, 0u);

  EXPECT_EQ(deque.size(), 2);
  EXPECT_FALSE(deque.empty());
  EXPECT_EQ(deque.front(), 1);
  EXPECT_EQ(deque.back(), 2);
  EXPECT_EQ(deque.pop_front(), 1);
  EXPECT_EQ(deque.pop_front(), 2);
  EXPECT_TRUE(deque.empty());

  deque.push_back(3);
  EXPECT_EQ(deque.pop_front(), 3);
}

TEST(DequeTest, SupportsNonTrivialElementTypes) {
  Deque<std::string, 4> deque;
  deque.push_back("alpha");
  deque.push_back("beta");
  EXPECT_EQ(deque.front(), "alpha");
  EXPECT_EQ(deque.back(), "beta");
  EXPECT_EQ(deque.pop_front(), "alpha");
  deque.push_back("gamma");
  EXPECT_EQ(deque.pop_front(), "beta");
  EXPECT_EQ(deque.pop_front(), "gamma");
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, SupportsPairElements) {
  Deque<std::pair<int, int>, 2> deque;
  deque.push_back({1, 2});
  deque.push_back({3, 4});
  EXPECT_EQ(deque.pop_front(), std::make_pair(1, 2));
  EXPECT_EQ(deque.pop_front(), std::make_pair(3, 4));
}

TEST(DequeTest, PushFrontPrepends) {
  Deque<int, 4> deque;
  deque.push_front(10);
  deque.push_front(20);
  EXPECT_EQ(deque.size(), 2);
  EXPECT_EQ(deque.front(), 20);
  EXPECT_EQ(deque.back(), 10);
  EXPECT_EQ(deque.pop_front(), 20);
  EXPECT_EQ(deque.pop_front(), 10);
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, PopBackTakesTheNewestOfPushBack) {
  Deque<int, 4> deque;
  deque.push_back(10);
  deque.push_back(20);
  EXPECT_EQ(deque.pop_back(), 20);
  EXPECT_EQ(deque.pop_back(), 10);
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, PushFrontOnAnEmptyDequeUnderflowsTheHead) {
  // h only ever moves; pushing to the front of an empty deque takes it below
  // zero, which is exactly why the counters are unsigned and CAPACITY divides
  // 2^32.
  Deque<int, 4> deque;
  ASSERT_EQ(deque.h, 0u);
  deque.push_front(7);
  EXPECT_EQ(deque.h, UINT32_MAX);
  EXPECT_EQ(deque.size(), 1);
  EXPECT_EQ(deque.front(), 7);
  EXPECT_EQ(deque.back(), 7);
  EXPECT_EQ(deque.pop_front(), 7);
  EXPECT_TRUE(deque.empty());
  EXPECT_EQ(deque.h, 0u);
}

TEST(DequeTest, PopBackOnAFrontPushedDequeUnderflowsTheTail) {
  Deque<int, 4> deque;
  deque.push_front(7);
  EXPECT_EQ(deque.pop_back(), 7) << "the only element is both the front and the back";
  EXPECT_TRUE(deque.empty());
  EXPECT_EQ(deque.h, deque.t);
}

TEST(DequeTest, FillsFromTheFront) {
  Deque<int, 4> deque;
  for (int i = 0; i < 4; i++) deque.push_front(i);
  EXPECT_TRUE(deque.full());
  EXPECT_EQ(deque.front(), 3);
  EXPECT_EQ(deque.back(), 0);
  for (int i = 3; i >= 0; i--) EXPECT_EQ(deque.pop_front(), i);
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, MixesBothEnds) {
  Deque<int, 8> deque;
  deque.push_back(1);
  deque.push_front(0);
  deque.push_back(2);
  deque.push_front(-1);
  EXPECT_EQ(deque.size(), 4);

  EXPECT_EQ(deque.pop_front(), -1);
  EXPECT_EQ(deque.pop_back(), 2);
  EXPECT_EQ(deque.pop_front(), 0);
  EXPECT_EQ(deque.pop_back(), 1);
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, IsUsableAsAStackFromEitherEnd) {
  Deque<int, 4> deque;
  for (int i = 0; i < 100; i++) {
    deque.push_back(i);
    EXPECT_EQ(deque.pop_back(), i);
    deque.push_front(i);
    EXPECT_EQ(deque.pop_front(), i);
  }
  EXPECT_TRUE(deque.empty());
}

TEST(DequeTest, MatchesADequeUnderRandomOperations) {
  constexpr int kCapacity = 4;
  constexpr int kSteps = 40000;

  for (uint32_t seed = 1; seed <= 8; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    std::mt19937 rng(seed);
    Deque<int, kCapacity> actual;
    std::deque<int> expected;
    int wraps = 0;
    int underflows = 0;
    int value = 0;

    for (int step = 0; step < kSteps; step++) {
      const int roll = std::uniform_int_distribution<int>(0, 99)(rng);

      if (roll < 30 && !actual.full()) {
        actual.push_back(value);
        expected.push_back(value);
        if ((actual.t & actual.MASK) == 0) wraps++;
        value++;
      } else if (roll < 60 && !actual.full()) {
        actual.push_front(value);
        expected.push_front(value);
        if (actual.h > actual.t) underflows++;
        value++;
      } else if (roll < 80 && !actual.empty()) {
        ASSERT_EQ(actual.pop_front(), expected.front()) << "step " << step;
        expected.pop_front();
      } else if (roll < 97 && !actual.empty()) {
        ASSERT_EQ(actual.pop_back(), expected.back()) << "step " << step;
        expected.pop_back();
      } else if (roll >= 97) {
        actual.clear();
        expected.clear();
      }

      ASSERT_EQ(actual.size(), (int)expected.size()) << "step " << step;
      ASSERT_EQ(actual.empty(), expected.empty()) << "step " << step;
      ASSERT_EQ(actual.full(), (int)expected.size() == kCapacity) << "step " << step;
      if (!expected.empty()) {
        ASSERT_EQ(actual.front(), expected.front()) << "step " << step;
        ASSERT_EQ(actual.back(), expected.back()) << "step " << step;
      }
    }

    EXPECT_GT(wraps, 0) << "the sequence never wrapped the buffer; seed " << seed;
    EXPECT_GT(underflows, 0) << "the head never went below the tail; seed " << seed;
  }
}

}  // namespace
