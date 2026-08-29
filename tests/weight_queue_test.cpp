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

using Key = uint32_t;
using Entry = std::pair<Key, int>;

// Weights far enough apart that no dial could hold them.
constexpr std::array<Key, 4> kSparse = {0, 7, 1000, 1000000};

// Weights a single step apart, so that two FIFOs routinely hold fronts that are
// adjacent keys. This is what stresses the choice of the smallest front; the
// sparse weights above never put two candidate keys next to each other.
constexpr std::array<Key, 4> kDense = {0, 1, 2, 5};

constexpr std::array<std::array<Key, 4>, 2> kWeightSets = {kSparse, kDense};

TEST(WeightQueueTest, IsEmptyAfterConstruction) {
  WeightQueue<int, 4, 16> queue(kSparse);
  EXPECT_TRUE(queue.empty());
  EXPECT_EQ(queue.size(), 0);
  EXPECT_EQ(queue.weight, 0u);
}

TEST(WeightQueueTest, PopsTheInitialEntry) {
  WeightQueue<int, 4, 16> queue(kSparse);
  queue.init(7);
  EXPECT_FALSE(queue.empty());
  EXPECT_EQ(queue.size(), 1);
  EXPECT_EQ(queue.pop(), Entry(0, 7));
  EXPECT_TRUE(queue.empty());
}

TEST(WeightQueueTest, PopsTheWeightsInAscendingOrder) {
  WeightQueue<int, 4, 16> queue(kSparse);
  queue.init(0);
  ASSERT_EQ(queue.pop(), Entry(0, 0));

  for (uint32_t index = 4; index-- > 0;) queue.push(index, int(index));
  for (uint32_t index = 0; index < 4; index++) {
    EXPECT_EQ(queue.pop(), Entry(kSparse[index], int(index))) << "weight " << kSparse[index];
  }
  EXPECT_TRUE(queue.empty());
}

TEST(WeightQueueTest, DoesNotCareHowFarApartTheWeightsAre) {
  // A dial over these keys would need a million buckets and would walk all of
  // them; here the gap costs nothing at all.
  constexpr std::array<Key, 2> kWeights = {1, 1000000000};
  WeightQueue<int, 2, 16> queue(kWeights);
  queue.init(0);
  ASSERT_EQ(queue.pop(), Entry(0, 0));

  queue.push(1, 1000000000);
  queue.push(0, 1);
  EXPECT_EQ(queue.pop(), Entry(1, 1));
  EXPECT_EQ(queue.pop(), Entry(1000000000, 1000000000));
  EXPECT_TRUE(queue.empty());
}

TEST(WeightQueueTest, ZeroWeightPushesStayAtTheCurrentKey) {
  constexpr std::array<Key, 2> kWeights = {0, 5};
  WeightQueue<int, 2, 16> queue(kWeights);
  queue.init(0);
  ASSERT_EQ(queue.pop(), Entry(0, 0));

  queue.push(1, 5);
  queue.push(0, 1);
  queue.push(0, 2);
  EXPECT_EQ(queue.pop(), Entry(0, 1));
  EXPECT_EQ(queue.pop(), Entry(0, 2));
  EXPECT_EQ(queue.weight, 0u);
  EXPECT_EQ(queue.pop(), Entry(5, 5));
}

TEST(WeightQueueTest, KeepsEveryEntrySharingAKey) {
  constexpr std::array<Key, 2> kWeights = {2, 2};  // two edge kinds, same weight
  WeightQueue<int, 2, 16> queue(kWeights);
  queue.init(0);
  ASSERT_EQ(queue.pop(), Entry(0, 0));
  queue.push(0, 10);
  queue.push(1, 20);
  queue.push(0, 30);

  std::multiset<int> popped;
  for (int i = 0; i < 3; i++) {
    auto [key, value] = queue.pop();
    EXPECT_EQ(key, 2u);
    popped.insert(value);
  }
  EXPECT_EQ(popped, std::multiset<int>({10, 20, 30}));
  EXPECT_TRUE(queue.empty());
}

TEST(WeightQueueTest, ReusesSlotsOfPoppedEntries) {
  // CAPACITY bounds what one FIFO holds at once, not the total number of
  // pushes: this walks 200 entries through FIFOs of 4.
  constexpr std::array<Key, 2> kWeights = {3, 10};
  WeightQueue<int, 2, 4> queue(kWeights);
  queue.init(0);
  Key key = 0;
  for (int i = 1; i <= 200; i++) {
    auto [popped_key, value] = queue.pop();
    EXPECT_EQ(value, i - 1);
    EXPECT_EQ(popped_key, key);
    const uint32_t index = i % 2;
    key += kWeights[index];
    queue.push(index, i);
  }
  EXPECT_EQ(queue.size(), 1);
}

TEST(WeightQueueTest, ClearEmptiesADrainedQueue) {
  WeightQueue<int, 4, 16> queue(kSparse);
  queue.init(0);
  ASSERT_EQ(queue.pop(), Entry(0, 0));
  queue.push(2, 1);
  ASSERT_EQ(queue.pop(), Entry(1000, 1));
  ASSERT_NE(queue.weight, 0u);

  queue.clear();
  EXPECT_EQ(queue.weight, 0u);
  EXPECT_EQ(queue.size(), 0);

  queue.init(5);
  EXPECT_EQ(queue.pop(), Entry(0, 5));
}

TEST(WeightQueueTest, ClearEmptiesAQueueWithEntriesLeft) {
  WeightQueue<int, 4, 16> queue(kSparse);
  queue.init(0);
  ASSERT_EQ(queue.pop(), Entry(0, 0));
  for (uint32_t index = 0; index < 4; index++) queue.push(index, int(index));

  queue.clear();
  EXPECT_TRUE(queue.empty());
  EXPECT_EQ(queue.size(), 0);
  for (uint32_t index = 0; index < 4; index++) {
    EXPECT_TRUE(queue.queues[index].empty()) << "queue " << index;
  }

  queue.init(9);
  EXPECT_EQ(queue.pop(), Entry(0, 9));
  EXPECT_TRUE(queue.empty());
}

TEST(WeightQueueTest, SupportsNonTrivialValueTypes) {
  constexpr std::array<Key, 2> kWeights = {1, 2};
  WeightQueue<std::string, 2, 8> queue(kWeights);
  queue.init("source");
  ASSERT_EQ(queue.pop().second, "source");
  queue.push(1, "beta");
  queue.push(0, "alpha");
  EXPECT_EQ(queue.pop().second, "alpha");
  EXPECT_EQ(queue.pop().second, "beta");
}

// Dijkstra over a random graph whose edge weights are far apart, once with the
// queue and once with a std::priority_queue. This is the shape the structure
// exists for, so it is worth exercising directly.
TEST(WeightQueueTest, MatchesADijkstraRunOnRandomGraphs) {
  constexpr int kVertices = 80;
  constexpr uint32_t kCapacity = 4096;
  constexpr Key kInf = UINT32_MAX;

  for (uint32_t seed = 1; seed <= 50; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    std::mt19937 rng(seed);

    std::vector<std::vector<std::pair<int, uint32_t>>> graph(kVertices);
    const int edges = std::uniform_int_distribution<int>(kVertices, 6 * kVertices)(rng);
    for (int e = 0; e < edges; e++) {
      const int u = std::uniform_int_distribution<int>(0, kVertices - 1)(rng);
      const int v = std::uniform_int_distribution<int>(0, kVertices - 1)(rng);
      const uint32_t index = std::uniform_int_distribution<uint32_t>(0, 3)(rng);
      graph[u].push_back({v, index});
    }

    std::vector<Key> actual(kVertices, kInf);
    WeightQueue<int, 4, kCapacity> queue(kSparse);
    Key last = 0;
    actual[0] = 0;
    queue.init(0);
    while (!queue.empty()) {
      auto [d, u] = queue.pop();
      ASSERT_GE(d, last) << "keys came out of order";
      last = d;
      if (d > actual[u]) continue;  // stale entry
      for (auto [v, index] : graph[u]) {
        const Key next = d + kSparse[index];
        if (next < actual[v]) {
          actual[v] = next;
          queue.push(index, v);
        }
      }
    }

    std::vector<Key> expected(kVertices, kInf);
    std::priority_queue<std::pair<Key, int>, std::vector<std::pair<Key, int>>, std::greater<>> heap;
    expected[0] = 0;
    heap.push({0, 0});
    while (!heap.empty()) {
      auto [d, u] = heap.top();
      heap.pop();
      if (d > expected[u]) continue;
      for (auto [v, index] : graph[u]) {
        const Key next = d + kSparse[index];
        if (next < expected[v]) {
          expected[v] = next;
          heap.push({next, v});
        }
      }
    }

    ASSERT_EQ(actual, expected);
  }
}

// On the weights DialQueue also takes, 0..K-1, the two have to agree.
TEST(WeightQueueTest, MatchesADialQueueOnDenseWeights) {
  constexpr int kVertices = 60;
  constexpr uint32_t kWeightCount = 8;
  constexpr uint32_t kCapacity = 2048;
  constexpr Key kInf = UINT32_MAX;

  std::array<Key, kWeightCount> weights{};
  for (uint32_t i = 0; i < kWeightCount; i++) weights[i] = i;

  for (uint32_t seed = 1; seed <= 30; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    std::mt19937 rng(seed);

    std::vector<std::vector<std::pair<int, uint32_t>>> graph(kVertices);
    const int edges = std::uniform_int_distribution<int>(kVertices, 4 * kVertices)(rng);
    for (int e = 0; e < edges; e++) {
      const int u = std::uniform_int_distribution<int>(0, kVertices - 1)(rng);
      const int v = std::uniform_int_distribution<int>(0, kVertices - 1)(rng);
      const uint32_t w = std::uniform_int_distribution<uint32_t>(0, kWeightCount - 1)(rng);
      graph[u].push_back({v, w});
    }

    std::vector<Key> actual(kVertices, kInf);
    WeightQueue<int, kWeightCount, kCapacity> queue(weights);
    actual[0] = 0;
    queue.init(0);
    while (!queue.empty()) {
      auto [d, u] = queue.pop();
      if (d > actual[u]) continue;
      for (auto [v, w] : graph[u]) {
        if (d + w < actual[v]) {
          actual[v] = d + w;
          queue.push(w, v);
        }
      }
    }

    std::vector<Key> expected(kVertices, kInf);
    DialQueue<int, kWeightCount, kCapacity> bucket;
    expected[0] = 0;
    bucket.push(0, 0);
    while (!bucket.empty()) {
      auto [d, u] = bucket.pop();
      if (d > expected[u]) continue;
      for (auto [v, w] : graph[u]) {
        if (d + w < expected[v]) {
          expected[v] = d + w;
          bucket.push(d + w, v);
        }
      }
    }

    ASSERT_EQ(actual, expected);
  }
}

// The invariant every FIFO is pushed to under, checked directly: each one is
// sorted, and the entries of the FIFO for weight w all sit in [key, key + w].
// Sortedness is what makes a pop the smallest of the fronts, and the window is
// why a FIFO is enough where a sorted container would otherwise be needed.
TEST(WeightQueueTest, KeepsEachQueueSortedUnderRandomOperations) {
  constexpr uint32_t kCapacity = 32;
  constexpr int kSteps = 20000;

  auto entries = [](const auto& deque) {
    std::vector<Key> keys;
    for (uint32_t i = deque.h; i != deque.t; i++) keys.push_back(deque.data[i & deque.MASK].first);
    return keys;
  };

  for (uint32_t seed = 1; seed <= 4; seed++) {
   for (const auto& weights : kWeightSets) {
    SCOPED_TRACE("seed " + std::to_string(seed) + ", weight " + std::to_string(weights[1]));
    std::mt19937 rng(seed);
    WeightQueue<int, 4, kCapacity> queue(weights);
    int value = 0;
    queue.init(value++);

    for (int step = 0; step < kSteps; step++) {
      SCOPED_TRACE("step " + std::to_string(step));
      const int roll = std::uniform_int_distribution<int>(0, 99)(rng);
      if (roll < 55 && queue.size() < (int)kCapacity) {
        queue.push(std::uniform_int_distribution<uint32_t>(0, 3)(rng), value++);
      } else if (!queue.empty()) {
        queue.pop();
      } else {
        queue.clear();  // init is only valid on a queue still at weight 0
        queue.init(value++);
      }

      for (uint32_t index = 0; index < 4; index++) {
        SCOPED_TRACE("queue " + std::to_string(index));
        const std::vector<Key> keys = entries(queue.queues[index]);
        ASSERT_EQ(queue.fronts[index], keys.empty() ? queue.MAX_WEIGHT : keys.front())
            << "the mirrored front disagrees with the FIFO";
        for (size_t i = 1; i < keys.size(); i++) ASSERT_LE(keys[i - 1], keys[i]) << "not sorted";
        for (const Key k : keys) {
          ASSERT_GE(k, queue.weight);
          ASSERT_LE(k, queue.weight + weights[index]) << "outside the window of its weight";
        }
      }
    }
   }
  }
}

// Random pushes and pops against a std::map of multisets, which is the same
// queue without any of the structure.
TEST(WeightQueueTest, MatchesAnOrderedModelUnderRandomOperations) {
  constexpr uint32_t kCapacity = 32;
  constexpr int kSteps = 20000;

  for (uint32_t seed = 1; seed <= 8; seed++) {
   for (const auto& weights : kWeightSets) {
    SCOPED_TRACE("seed " + std::to_string(seed) + ", weight " + std::to_string(weights[1]));
    std::mt19937 rng(seed);
    WeightQueue<int, 4, kCapacity> actual(weights);
    std::map<Key, std::multiset<int>> expected;
    Key key = 0;  // mirrors actual.weight
    int value = 0;

    actual.init(value);
    expected[0].insert(value);
    value++;

    for (int step = 0; step < kSteps; step++) {
      SCOPED_TRACE("step " + std::to_string(step));
      const int roll = std::uniform_int_distribution<int>(0, 99)(rng);

      if (roll < 55 && actual.size() < (int)kCapacity) {
        const uint32_t index = std::uniform_int_distribution<uint32_t>(0, 3)(rng);
        actual.push(index, value);
        expected[key + weights[index]].insert(value);
        value++;
      } else if (roll < 95 && !actual.empty()) {
        auto [popped_key, popped] = actual.pop();
        ASSERT_EQ(popped_key, expected.begin()->first);
        ASSERT_EQ(actual.weight, popped_key);
        ASSERT_GE(popped_key, key);
        key = popped_key;
        auto& bucket = expected[key];
        const auto it = bucket.find(popped);
        ASSERT_NE(it, bucket.end()) << "value " << popped << " was not stored";
        bucket.erase(it);
        if (bucket.empty()) expected.erase(key);
      } else if (roll >= 95) {
        actual.clear();
        expected.clear();
        key = 0;
        actual.init(value);
        expected[0].insert(value);
        value++;
      }

      ASSERT_EQ(actual.empty(), expected.empty());
      int total = 0;
      for (const auto& [k, bucket] : expected) total += (int)bucket.size();
      ASSERT_EQ(actual.size(), total);
    }
   }
  }
}

}  // namespace
