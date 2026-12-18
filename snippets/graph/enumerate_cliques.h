#pragma once

#include <bit>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"


// Calls f(clique) once for each nonempty clique of a simple undirected graph on n vertices with
// the given edges, clique being a std::vector<int> of its vertices, in O(n + m sqrt(m)) plus O(1)
// per clique. Each edge points to the endpoint of larger degree, so that a vertex has at most
// sqrt(2m) out-neighbours; the cliques whose lowest vertex is a are found among those of a as
// bitmasks, so there must be at most 64 of them (m <= 2080 is enough).
template <class F>
void EnumerateCliques(int n, const std::vector<std::pair<int, int>>& edges, F f) {
  std::vector<int> deg(n), index(n, -1);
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
  std::vector<int> clique;
  std::vector<uint64_t> adj;  // adj[i]: the out-neighbours of a adjacent to its i-th one
  auto dfs = [&](auto& self, uint64_t candidates) -> void {
    f(clique);
    for (; candidates; candidates &= candidates - 1) {
      const int i = std::countr_zero(candidates);
      clique.push_back(out[clique[0]][i]);
      self(self, candidates & adj[i]);
      clique.pop_back();
    }
  };
  for (int a = 0; a < n; a++) {
    const auto up = out[a];
    assert(up.size() <= 64);
    for (int i = 0; i < (int)up.size(); i++) index[up[i]] = i;
    adj.assign(up.size(), 0);
    for (int i = 0; i < (int)up.size(); i++) {
      for (const int c : out[up[i]]) {
        if (index[c] >= 0) {
          adj[i] |= 1ULL << index[c];
          adj[index[c]] |= 1ULL << i;
        }
      }
    }
    clique = {a};
    dfs(dfs, up.size() == 64 ? ~0ULL : (1ULL << up.size()) - 1);
    for (const int b : up) index[b] = -1;
  }
}
