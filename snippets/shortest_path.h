#pragma once

#include "snippets/containers.h"


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/shortest_path.h
template <typename T, uint32_t NUM_BUCKETS, uint32_t CAPACITY>
class DialQueue {
public:
  static_assert(std::has_single_bit(NUM_BUCKETS));
  static constexpr uint32_t MASK = NUM_BUCKETS - 1;

  std::array<Deque<T, CAPACITY>, NUM_BUCKETS> buckets;
  uint32_t min_weight = 0;
  int count = 0;

  inline bool empty() const { return count == 0; }
  inline int size() const { return count; }

  inline void clear() {
    if (count > 0) for (auto& bucket : buckets) bucket.clear();
    min_weight = 0;
    count = 0;
  }

  inline void push(uint32_t weight, const T& node_index) {
    assert(weight - min_weight < NUM_BUCKETS);
    buckets[weight & MASK].push_back(node_index);
    count++;
  }

  inline std::pair<uint32_t, T> pop() {
    assert(!empty());
    while (buckets[min_weight & MASK].empty()) min_weight++;
    Deque<T, CAPACITY>& bucket = buckets[min_weight & MASK];
    count--;
    return {min_weight, bucket.pop_front()};
  }
};


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/shortest_path.h
template <typename T, uint32_t NUM_WEIGHTS, uint32_t CAPACITY>
class WeightQueue {
public:
  using Weight = uint32_t;
  static constexpr Weight MAX_WEIGHT = ~Weight(0);
  using Entry = std::pair<Weight, T>;

  std::array<Weight, NUM_WEIGHTS> weights;
  std::array<Weight, NUM_WEIGHTS> fronts;
  Weight weight = 0;
  int count = 0;
  std::array<Deque<Entry, CAPACITY>, NUM_WEIGHTS> queues;

  WeightQueue(const std::array<Weight, NUM_WEIGHTS>& weights) : weights(weights) {
    fronts.fill(MAX_WEIGHT);
  }

  inline bool empty() const { return count == 0; }
  inline int size() const { return count; }

  inline void clear() {
    if (count > 0) for (auto& queue : queues) queue.clear();
    fronts.fill(MAX_WEIGHT);
    weight = 0;
    count = 0;
  }

  inline void init(const T& node_index) {
    assert(weight == 0);
    queues[0].push_front({0, node_index});
    fronts[0] = 0;
    count++;
  }

  inline void push(uint32_t weight_index, const T& node_index) {
    const Weight pushed = weight + weights[weight_index];
    if (queues[weight_index].empty()) fronts[weight_index] = pushed;
    queues[weight_index].push_back({pushed, node_index});
    count++;
  }

  std::pair<Weight, T> pop() {
    assert(!empty());
    uint32_t best = 0;
    Weight best_weight = MAX_WEIGHT;
    for (uint32_t weight_index = 0; weight_index < NUM_WEIGHTS; weight_index++) {
      if (fronts[weight_index] >= best_weight) continue;
      best_weight = fronts[weight_index];
      best = weight_index;
      if (best_weight == weight) break;
    }
    weight = best_weight;
    count--;
    Deque<Entry, CAPACITY>& queue = queues[best];
    const Entry entry = queue.pop_front();
    fronts[best] = queue.empty() ? MAX_WEIGHT : queue.front().first;
    return entry;
  }
};
