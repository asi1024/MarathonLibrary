#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/graph/radix_heap.h"


// Shortest paths from s for nonnegative integer costs, by Dijkstra's algorithm with a radix heap
// in O(M log C), C the largest distance. g[v] holds {head, cost}. Returns {dist, parent}: parent[v]
// is the vertex before v on a shortest path; dist[v] = parent[v] = -1 where v is unreachable, and
// parent[s] = -1.
template <class G>
std::pair<std::vector<long long>, std::vector<int>> Dijkstra(const G& g, int s) {
  const int n = g.size();
  std::vector<long long> dist(n, -1);
  std::vector<int> parent(n, -1);
  RadixHeap<uint64_t, int> heap;
  dist[s] = 0;
  heap.push(0, s);
  while (!heap.empty()) {
    const auto [key, v] = heap.pop();
    const long long d = key;
    if (d != dist[v]) continue;
    for (const auto& [u, cost] : g[v]) {
      const long long next = d + cost;
      if (dist[u] < 0 || next < dist[u]) {
        dist[u] = next;
        parent[u] = v;
        heap.push(next, u);
      }
    }
  }
  return {std::move(dist), std::move(parent)};
}
