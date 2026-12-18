#pragma once

#include <span>
#include <utility>
#include <vector>


// A static graph in compressed sparse row form: g[v] is a span over the entries of v, in the order
// they were given. E is what an entry holds: the head of an edge, or {head, id}, {head, cost}, ...
//
// Example: an undirected graph, then one with costs.
//
//   std::vector<std::pair<int, int>> edges;
//   for (auto [u, v] : input) edges.push_back({u, v}), edges.push_back({v, u});
//   CsrGraph<int> g(n, edges);
//   for (int u : g[v]) std::cout << u << "\n";
//
//   std::vector<std::pair<int, std::pair<int, long long>>> edges;
//   for (auto [u, v, w] : input) edges.push_back({u, {v, w}}), edges.push_back({v, {u, w}});
//   CsrGraph<std::pair<int, long long>> g(n, edges);
//   for (auto [u, w] : g[v]) std::cout << u << " " << w << "\n";
//
// A snippet that takes such a g takes a std::vector<std::vector<E>> as well.

template <class E = int>
class CsrGraph {
public:
  std::vector<int> start;  // the entries of v are adj[start[v], start[v + 1])
  std::vector<E> adj;

  CsrGraph() : start(1, 0) {}

  // edges[i] = {v, entry} puts entry in the list of v; add both directions for an undirected edge.
  CsrGraph(int n, const std::vector<std::pair<int, E>>& edges)
      : start(n + 1, 0), adj(edges.size()) {
    for (const auto& [v, entry] : edges) start[v + 1]++;
    for (int v = 0; v < n; v++) start[v + 1] += start[v];
    std::vector<int> pos(start.begin(), start.end() - 1);
    for (const auto& [v, entry] : edges) adj[pos[v]++] = entry;
  }

  inline int size() const { return start.size() - 1; }
  inline std::span<const E> operator[](int v) const {
    return {adj.data() + start[v], adj.data() + start[v + 1]};
  }
};
