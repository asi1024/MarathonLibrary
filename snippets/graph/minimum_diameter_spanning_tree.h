#pragma once

#include <algorithm>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/dijkstra.h"


// Minimum diameter spanning tree of a connected undirected graph with nonnegative integer costs,
// in O(NM log C + N^2 log N). edges[i] = {a, b, cost}. Returns {diameter, edge ids of the tree}.
// The tree is the shortest path tree from an absolute center, the point on an edge whose farthest
// vertex is nearest; the diameter is twice that distance (Hassin and Tamir).
template <class T>
std::pair<long long, std::vector<int>> MinimumDiameterSpanningTree(
    int n, const std::vector<std::tuple<int, int, T>>& edges) {
  std::vector<std::pair<int, std::pair<int, long long>>> arcs;
  for (const auto& [a, b, cost] : edges) {
    arcs.push_back({a, {b, cost}});
    arcs.push_back({b, {a, cost}});
  }
  std::vector<std::vector<long long>> dist(n);
  std::vector<std::vector<int>> order(n, std::vector<int>(n));  // farthest first
  {
    const CsrGraph<std::pair<int, long long>> g(n, arcs);
    for (int v = 0; v < n; v++) {
      dist[v] = Dijkstra(g, v).first;
      std::iota(order[v].begin(), order[v].end(), 0);
      const auto& d = dist[v];
      std::sort(order[v].begin(), order[v].end(), [&](int x, int y) { return d[x] > d[y]; });
    }
  }
  // best is the diameter, twice the eccentricity of the center. The center is at ta / 2 from a
  // and tb / 2 from b on edge e, or at vertex a if e < 0.
  int center_a = 0, center_b = 0, center_e = -1;
  long long ta = 0, tb = 0, best = 2 * dist[0][order[0][0]];
  for (int v = 1; v < n; v++) {
    if (2 * dist[v][order[v][0]] < best) best = 2 * dist[v][order[v][0]], center_a = center_b = v;
  }
  for (int e = 0; e < (int)edges.size(); e++) {
    const auto [a, b, w] = edges[e];
    if (a == b) continue;
    // The vertices order[a][0, i] are reached through b and the others through a; the farthest
    // of each are as far at (via_b + w - via_a) / 2 from a.
    long long via_b = -1;
    for (int i = 0; i + 1 < n; i++) {
      via_b = std::max(via_b, dist[b][order[a][i]]);
      const long long via_a = dist[a][order[a][i + 1]];
      if (via_b <= via_a + w && via_a + via_b + w < best) {
        best = via_a + via_b + w;
        center_a = a, center_b = b, center_e = e;
        ta = via_b + w - via_a, tb = via_a + w - via_b;
      }
    }
  }
  // The shortest path tree, with costs doubled, from a new vertex n joined to the center.
  for (auto& arc : arcs) arc.second.second *= 2;
  arcs.push_back({n, {center_a, ta}});
  arcs.push_back({n, {center_b, tb}});
  const auto [d, parent] = Dijkstra(CsrGraph<std::pair<int, long long>>(n + 1, arcs), n);
  std::vector<int> tree;
  std::vector<bool> done(n, false);
  for (int e = 0; e < (int)edges.size(); e++) {
    const auto [a, b, cost] = edges[e];
    const long long w = 2 * (long long)cost;
    for (const auto& [u, v] : {std::pair{a, b}, std::pair{b, a}}) {
      if (parent[v] == u && d[u] + w == d[v] && !done[v]) done[v] = true, tree.push_back(e);
    }
  }
  if (center_e >= 0 && parent[center_a] == n && parent[center_b] == n) tree.push_back(center_e);
  return {best, std::move(tree)};
}
