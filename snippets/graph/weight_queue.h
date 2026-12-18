#pragma once

#include <array>
#include <cassert>
#include <cstdint>
#include <utility>

#include "snippets/data_structure/deque.h"


// A priority queue for Dijkstra's algorithm on edges of NUM_WEIGHTS different weights, of any size:
// a FIFO per weight, each for up to CAPACITY entries at a time, a power of two. push takes the
// index of a weight, not a key: the key is that weight past the last popped one. It is a large
// object, so make it static.
//
// Example: shortest paths from s, an entry of g[v] being {head, index of the weight}.
//
//   constexpr std::array<uint32_t, 3> WEIGHTS = {1, 10, 100};
//   static WeightQueue<int, 3, 1 << 16> queue(WEIGHTS);
//   std::vector<uint32_t> dist(n, UINT32_MAX);
//   queue.clear();
//   dist[s] = 0;
//   queue.init(s);
//   while (!queue.empty()) {
//     auto [d, v] = queue.pop();
//     if (d > dist[v]) continue;
//     for (auto [u, i] : g[v]) {
//       if (d + WEIGHTS[i] >= dist[u]) continue;
//       dist[u] = d + WEIGHTS[i];
//       queue.push(i, u);
//     }
//   }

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
