#pragma once

#include <algorithm>
#include <cstdlib>
#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"


// An Eulerian trail by Hierholzer's algorithm in O(n + m), of the graph with n >= 1 vertices and
// edges[i] = {u, v}, directed from u to v if DIRECTED. Returns {vertices, edges}, where edges[i]
// goes from vertices[i] to vertices[i + 1], or empty vectors if there is no Eulerian trail.
template <bool DIRECTED>
std::pair<std::vector<int>, std::vector<int>> EulerianTrail(
    int n, const std::vector<std::pair<int, int>>& edges) {
  const int m = edges.size();
  std::vector<std::pair<int, std::pair<int, int>>> entries;  // {tail, {head, id}}
  std::vector<int> degree(n);  // out - in if DIRECTED, else the degree
  for (int i = 0; i < m; i++) {
    const auto [u, v] = edges[i];
    entries.push_back({u, {v, i}});
    if (!DIRECTED) entries.push_back({v, {u, i}});
    degree[u]++;
    degree[v] += DIRECTED ? -1 : 1;
  }
  // Start at the vertex with an out-edge to spare (an odd vertex if undirected), if any.
  int start = m > 0 ? edges[0].first : 0, unbalanced = 0;
  for (int v = 0; v < n; v++) {
    const int excess = DIRECTED ? degree[v] : degree[v] & 1;
    unbalanced += std::abs(excess);
    if (excess > 0) start = v;
  }
  if (unbalanced > 2) return {};
  const CsrGraph<std::pair<int, int>> g(n, entries);
  std::vector<int> next(g.start.begin(), g.start.end() - 1), vertices, trail;
  std::vector<char> used(m);
  std::vector<std::pair<int, int>> stack = {{start, -1}};  // {vertex, edge into it}
  while (!stack.empty()) {
    const auto [v, e] = stack.back();
    while (next[v] < g.start[v + 1] && used[g.adj[next[v]].second]) next[v]++;
    if (next[v] == g.start[v + 1]) {
      // v is stuck, so it comes next from the end of the trail.
      vertices.push_back(v);
      if (e >= 0) trail.push_back(e);
      stack.pop_back();
    } else {
      const auto [u, id] = g.adj[next[v]++];
      used[id] = true;
      stack.push_back({u, id});
    }
  }
  if ((int)trail.size() < m) return {};  // the edges are not connected
  std::reverse(vertices.begin(), vertices.end());
  std::reverse(trail.begin(), trail.end());
  return {vertices, trail};
}
