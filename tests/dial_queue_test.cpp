#include <gtest/gtest.h>

// The snippets rely on the prelude of main.cpp for the standard headers.
#include <array>
#include <cassert>
#include <cstdint>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "snippets/shortest_path.h"

namespace {

using Entry = std::pair<uint32_t, int>;

TEST(DialQueueTest, IsEmptyAfterConstruction) {
  DialQueue<int, 8, 16> queue;
  EXPECT_TRUE(queue.empty());
  EXPECT_EQ(queue.size(), 0);
}

TEST(DialQueueTest, PopsASingleEntry) {
  DialQueue<int, 8, 16> queue;
  queue.push(3, 30);
  EXPECT_FALSE(queue.empty());
  EXPECT_EQ(queue.size(), 1);
  EXPECT_EQ(queue.pop(), Entry(3, 30));
  EXPECT_TRUE(queue.empty());
}

TEST(DialQueueTest, PopsInAscendingKeyOrder) {
  DialQueue<int, 8, 16> queue;
  queue.push(5, 50);
  queue.push(1, 10);
  queue.push(4, 40);
  queue.push(0, 0);

  EXPECT_EQ(queue.pop(), Entry(0, 0));
  EXPECT_EQ(queue.pop(), Entry(1, 10));
  EXPECT_EQ(queue.pop(), Entry(4, 40));
  EXPECT_EQ(queue.pop(), Entry(5, 50));
  EXPECT_TRUE(queue.empty());
}

TEST(DialQueueTest, KeepsEveryEntrySharingAKey) {
  DialQueue<int, 8, 16> queue;
  queue.push(2, 10);
  queue.push(2, 20);
  queue.push(2, 30);

  std::multiset<int> popped;
  for (int i = 0; i < 3; i++) {
    auto [key, value] = queue.pop();
    EXPECT_EQ(key, 2u);
    popped.insert(value);
  }
  EXPECT_EQ(popped, std::multiset<int>({10, 20, 30}));
  EXPECT_TRUE(queue.empty());
}

TEST(DialQueueTest, AcceptsAPushAtTheFarEndOfTheWindow) {
  DialQueue<int, 8, 16> queue;
  queue.push(0, 1);
  queue.push(7, 2);  // key + NUM_BUCKETS - 1, the last key still in range
  EXPECT_EQ(queue.pop(), Entry(0, 1));
  EXPECT_EQ(queue.pop(), Entry(7, 2));
}

TEST(DialQueueTest, TheWindowSlidesAsKeysAreDrained) {
  // Pushing beyond NUM_BUCKETS is fine as long as it stays within the window
  // that the current drain position defines.
  DialQueue<int, 8, 16> queue;
  queue.push(0, 0);
  for (int i = 1; i <= 40; i++) {
    auto [key, value] = queue.pop();
    EXPECT_EQ(key, uint32_t(i - 1));
    EXPECT_EQ(value, i - 1);
    queue.push(key + 1, i);  // the key climbs far past NUM_BUCKETS
  }
  EXPECT_EQ(queue.pop(), Entry(40, 40));
  EXPECT_TRUE(queue.empty());
}

TEST(DialQueueTest, SkipsEmptyBucketsWhenTheKeyJumps) {
  DialQueue<int, 8, 64> queue;
  queue.push(0, 0);
  ASSERT_EQ(queue.pop(), Entry(0, 0));

  queue.push(6, 60);  // six empty buckets to walk past
  EXPECT_EQ(queue.pop(), Entry(6, 60));
  EXPECT_EQ(queue.min_weight, 6u);
}

TEST(DialQueueTest, ReusesSlotsOfPoppedEntries) {
  // CAPACITY bounds what one bucket holds at once, not total pushes: this
  // pushes 100 entries through buckets that never hold more than one.
  DialQueue<int, 8, 2> queue;
  queue.push(0, 0);
  for (int i = 1; i <= 100; i++) {
    queue.push(uint32_t(i), i);
    EXPECT_EQ(queue.size(), 2);
    EXPECT_EQ(queue.pop(), Entry(uint32_t(i - 1), i - 1));
  }
  EXPECT_EQ(queue.pop(), Entry(100, 100));
  EXPECT_TRUE(queue.empty());
}

TEST(DialQueueTest, ClearEmptiesADrainedQueue) {
  DialQueue<int, 8, 16> queue;
  queue.push(3, 30);
  queue.pop();
  ASSERT_TRUE(queue.empty());
  ASSERT_NE(queue.min_weight, 0u);

  queue.clear();
  EXPECT_EQ(queue.min_weight, 0u);
  EXPECT_EQ(queue.size(), 0);

  queue.push(1, 10);
  EXPECT_EQ(queue.pop(), Entry(1, 10));
}

TEST(DialQueueTest, ClearEmptiesAQueueWithEntriesLeft) {
  DialQueue<int, 8, 16> queue;
  queue.push(1, 10);
  queue.push(5, 50);
  queue.push(5, 51);

  queue.clear();
  EXPECT_TRUE(queue.empty());
  EXPECT_EQ(queue.size(), 0);
  for (int i = 0; i < 8; i++) EXPECT_TRUE(queue.buckets[i].empty()) << "bucket " << i;

  queue.push(2, 20);
  EXPECT_EQ(queue.pop(), Entry(2, 20));
  EXPECT_TRUE(queue.empty());
}

TEST(DialQueueTest, HandlesASingleBucket) {
  // NUM_BUCKETS == 1 only admits pushes at the current key.
  DialQueue<int, 1, 8> queue;
  queue.push(0, 10);
  queue.push(0, 11);
  EXPECT_EQ(queue.size(), 2);

  std::multiset<int> popped;
  popped.insert(queue.pop().second);
  popped.insert(queue.pop().second);
  EXPECT_EQ(popped, std::multiset<int>({10, 11}));
  EXPECT_TRUE(queue.empty());
}

TEST(DialQueueTest, SupportsNonTrivialValueTypes) {
  DialQueue<std::string, 4, 8> queue;
  queue.push(2, "beta");
  queue.push(1, "alpha");
  EXPECT_EQ(queue.pop().second, "alpha");
  EXPECT_EQ(queue.pop().second, "beta");
}

// Dijkstra over a random graph, once with the bucket queue and once with a
// std::priority_queue, comparing the distance arrays. This is the shape the
// structure exists for, so it is worth exercising directly.
TEST(DialQueueTest, MatchesADijkstraRunOnRandomGraphs) {
  constexpr int kVertices = 60;
  constexpr uint32_t kMaxWeight = 7;
  constexpr uint32_t kNumBuckets = 8;  // must exceed kMaxWeight
  constexpr uint32_t kCapacity = 1024;

  for (uint32_t seed = 1; seed <= 20; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    std::mt19937 rng(seed);

    std::vector<std::vector<std::pair<int, uint32_t>>> graph(kVertices);
    const int edges = std::uniform_int_distribution<int>(kVertices, 4 * kVertices)(rng);
    for (int e = 0; e < edges; e++) {
      const int u = std::uniform_int_distribution<int>(0, kVertices - 1)(rng);
      const int v = std::uniform_int_distribution<int>(0, kVertices - 1)(rng);
      const uint32_t w = std::uniform_int_distribution<uint32_t>(1, kMaxWeight)(rng);
      graph[u].push_back({v, w});
    }

    constexpr uint32_t kInf = UINT32_MAX;
    std::vector<uint32_t> actual(kVertices, kInf);
    DialQueue<int, kNumBuckets, kCapacity> queue;
    actual[0] = 0;
    queue.push(0, 0);
    while (!queue.empty()) {
      auto [d, u] = queue.pop();
      if (d > actual[u]) continue;  // stale entry
      for (auto [v, w] : graph[u]) {
        if (d + w < actual[v]) {
          actual[v] = d + w;
          queue.push(d + w, v);
        }
      }
    }

    std::vector<uint32_t> expected(kVertices, kInf);
    std::priority_queue<std::pair<uint32_t, int>, std::vector<std::pair<uint32_t, int>>,
                        std::greater<>>
        heap;
    expected[0] = 0;
    heap.push({0, 0});
    while (!heap.empty()) {
      auto [d, u] = heap.top();
      heap.pop();
      if (d > expected[u]) continue;
      for (auto [v, w] : graph[u]) {
        if (d + w < expected[v]) {
          expected[v] = d + w;
          heap.push({d + w, v});
        }
      }
    }

    ASSERT_EQ(actual, expected);
  }
}

// Random push/pop against a std::map of multisets, staying inside the window
// the structure requires.
TEST(DialQueueTest, MatchesAnOrderedModelUnderRandomOperations) {
  constexpr uint32_t kNumBuckets = 8;
  constexpr uint32_t kCapacity = 32;
  constexpr int kSteps = 20000;

  for (uint32_t seed = 1; seed <= 8; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    std::mt19937 rng(seed);
    DialQueue<int, kNumBuckets, kCapacity> actual;
    std::map<uint32_t, std::multiset<int>> expected;
    int value = 0;
    int wraps = 0;

    auto smallest_key = [&]() { return expected.begin()->first; };

    for (int step = 0; step < kSteps; step++) {
      const int roll = std::uniform_int_distribution<int>(0, 99)(rng);

      if (roll < 55 && actual.size() < (int)kCapacity) {
        const uint32_t offset = std::uniform_int_distribution<uint32_t>(0, kNumBuckets - 1)(rng);
        const uint32_t key = actual.min_weight + offset;
        actual.push(key, value);
        expected[key].insert(value);
        if ((key & actual.MASK) == 0) wraps++;
        value++;
      } else if (roll < 95 && !actual.empty()) {
        auto [key, popped] = actual.pop();
        ASSERT_EQ(key, smallest_key()) << "step " << step;
        auto& bucket = expected[key];
        const auto it = bucket.find(popped);
        ASSERT_NE(it, bucket.end()) << "step " << step << ": value " << popped << " was not stored";
        bucket.erase(it);
        if (bucket.empty()) expected.erase(key);
      } else if (roll >= 95) {
        actual.clear();
        expected.clear();
      }

      ASSERT_EQ(actual.empty(), expected.empty()) << "step " << step;
      int total = 0;
      for (const auto& [key, bucket] : expected) total += (int)bucket.size();
      ASSERT_EQ(actual.size(), total) << "step " << step;
    }

    EXPECT_GT(wraps, 0) << "the sequence never wrapped the bucket ring; seed " << seed;
  }
}

}  // namespace
