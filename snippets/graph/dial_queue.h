#pragma once

#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <utility>

#include "snippets/data_structure/deque.h"


// A priority queue for Dijkstra's algorithm on small integer weights: a ring of NUM_BUCKETS FIFOs,
// a power of two above the largest weight, each for up to CAPACITY entries at a time, also a power
// of two. It is a large object, so make it static.
//
// Example: shortest paths from s for weights below 8, an entry of g[v] being {head, weight}.
//
//   static DialQueue<int, 8, 1 << 16> queue;
//   std::vector<uint32_t> dist(n, UINT32_MAX);
//   queue.clear();
//   dist[s] = 0;
//   queue.push(0, s);
//   while (!queue.empty()) {
//     auto [d, v] = queue.pop();
//     if (d > dist[v]) continue;
//     for (auto [u, w] : g[v]) {
//       if (d + w >= dist[u]) continue;
//       dist[u] = d + w;
//       queue.push(d + w, u);
//     }
//   }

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
