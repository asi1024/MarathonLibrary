#pragma once

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"


// Calls f(a, b, c) once for each triangle {a, b, c} of a simple undirected graph on n vertices
// with the given edges, in O(n + m sqrt(m)). Each edge points to the endpoint of larger degree, so
// that a vertex has at most sqrt(2m) out-neighbours.
template <class F>
void EnumerateTriangles(int n, const std::vector<std::pair<int, int>>& edges, F f) {
  std::vector<int> deg(n), mark(n, -1);
  for (const auto& [u, v] : edges) {
    deg[u]++;
    deg[v]++;
  }
  std::vector<std::pair<int, int>> arcs;
  arcs.reserve(edges.size());
  for (const auto& [u, v] : edges) {
    if (deg[u] < deg[v] || (deg[u] == deg[v] && u < v)) {
      arcs.push_back({u, v});
    } else {
      arcs.push_back({v, u});
    }
  }
  const CsrGraph<> out(n, arcs);
  for (int a = 0; a < n; a++) {
    for (const int b : out[a]) mark[b] = a;
    for (const int b : out[a]) {
      for (const int c : out[b]) {
        if (mark[c] == a) f(a, b, c);
      }
    }
  }
}
