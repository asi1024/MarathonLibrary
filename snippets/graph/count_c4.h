#pragma once

#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"


// For each edge of an undirected graph on n vertices with the given edges, parallel edges allowed
// but no loops, the number of 4-cycles through it, in O(n + m sqrt(m)). The vertices are renumbered
// by degree and parallel edges merged into one of weight their number; a 4-cycle is counted from
// its largest vertex v, as two paths v - w - x with w and x below v.
inline std::vector<int64_t> CountC4(int n, const std::vector<std::pair<int, int>>& edges) {
  const int m = edges.size();
  std::vector<int> deg(n), rank(n), first(m + 2);
  for (const auto& [u, v] : edges) {
    deg[u]++;
    deg[v]++;
  }
  for (int v = 0; v < n; v++) first[deg[v] + 1]++;
  for (int d = 0; d <= m; d++) first[d + 1] += first[d];
  for (int v = 0; v < n; v++) rank[v] = first[deg[v]]++;
  std::vector<std::pair<int, std::pair<int, int>>> tops(m), halves;
  for (int i = 0; i < m; i++) {
    const auto [a, b] = std::minmax(rank[edges[i].first], rank[edges[i].second]);
    tops[i] = {b, {a, i}};
  }
  const CsrGraph<std::pair<int, int>> below(n, tops);
  std::vector<int> simple(m), last(n, -1), id(n);  // simple[i]: the merged edge of edge i
  std::vector<int64_t> weight;
  for (int b = 0; b < n; b++) {
    for (const auto& [a, i] : below[b]) {
      if (last[a] != b) {
        last[a] = b;
        id[a] = weight.size();
        halves.push_back({b, {a, id[a]}});
        halves.push_back({a, {b, id[a]}});
        weight.push_back(0);
      }
      weight[id[a]]++;
      simple[i] = id[a];
    }
  }
  // An entry of g[w] is {x, merged edge}: the neighbours below w, then those above in increasing
  // order, as the merged edges were made in increasing order of their larger endpoint.
  const CsrGraph<std::pair<int, int>> g(n, halves);
  std::vector<int64_t> paths(n), count(weight.size()), result(m);
  std::vector<int> size(n);  // g[w].first(size[w]): the neighbours of w below v
  for (int w = 0; w < n; w++) size[w] = g[w].size();
  for (int v = n - 1; v >= 0; v--) {
    for (const auto& [w, e] : g[v].first(size[v])) size[w]--;  // v was the last of them
    const auto low = g[v].first(size[v]);
    for (const auto& [w, e] : low) {
      for (const auto& [x, f] : g[w].first(size[w])) paths[x] += weight[e] * weight[f];
    }
    for (const auto& [w, e] : low) {
      const int64_t we = weight[e];
      int64_t sum = 0;
      for (const auto& [x, f] : g[w].first(size[w])) {
        const int64_t others = paths[x] - we * weight[f];  // through another neighbour of v
        sum += others * weight[f];
        count[f] += others * we;
      }
      count[e] += sum;
    }
    for (const auto& [w, e] : low) {
      for (const auto& [x, f] : g[w].first(size[w])) paths[x] = 0;
    }
  }
  for (int i = 0; i < m; i++) result[i] = count[simple[i]];
  return result;
}
