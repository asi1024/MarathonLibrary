#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <utility>
#include <vector>


// A tree decomposition of width at most 2 of a simple undirected graph, if its treewidth is at most
// 2, in O(n + m) expected: vertices of degree at most 2 are eliminated, each joining its neighbors.
// The bag of v is v and neighbors[v]; the tree has an edge from v to parent[v] (a forest, a tree
// per component).
class TreeDecompositionWidth2 {
public:
  std::vector<int> order;  // elimination order, children first; all n vertices iff treewidth <= 2
  std::vector<std::array<int, 2>> neighbors;  // the neighbors of v when eliminated, -1 for none
  std::vector<int> parent;  // the first of neighbors[v] to be eliminated, -1 for none

  TreeDecompositionWidth2(int n, const std::vector<std::pair<int, int>>& edges)
      : neighbors(n, {-1, -1}), parent(n, -1) {
    const int m = edges.size();
    // Adjacency lists in next and to, kept free of multiple edges by a hash set of the edges.
    std::vector<int> degree(n, 0), head(n, -1), position(n, -1), next, to;
    next.reserve(2 * (n + m));
    to.reserve(2 * (n + m));
    const int bits = std::bit_width(unsigned(2 * (n + m)));
    std::vector<uint64_t> table(1 << bits, 0);  // linear probing, 0 for empty
    auto add = [&](int u, int v) {
      const uint64_t key = uint64_t(std::min(u, v)) << 32 | std::max(u, v);
      uint64_t i = key * 0x9E3779B97F4A7C15 >> (64 - bits);
      for (; table[i] != 0; i = (i + 1) & (table.size() - 1)) {
        if (table[i] == key) return;
      }
      table[i] = key;
      for (const auto& [a, b] : {std::pair{u, v}, std::pair{v, u}}) {
        next.push_back(head[a]);
        head[a] = to.size();
        to.push_back(b);
        degree[a]++;
      }
    };
    for (const auto& [u, v] : edges) add(u, v);
    std::vector<int> stack;  // may hold a vertex more than once
    for (int v = 0; v < n; v++) {
      if (degree[v] <= 2) stack.push_back(v);
    }
    while (!stack.empty()) {
      const int v = stack.back();
      stack.pop_back();
      if (position[v] >= 0) continue;
      position[v] = order.size();
      order.push_back(v);
      int k = 0;
      for (int e = head[v]; e >= 0; e = next[e]) {
        if (position[to[e]] < 0) neighbors[v][k++] = to[e];
      }
      for (int i = 0; i < k; i++) degree[neighbors[v][i]]--;
      if (k == 2) add(neighbors[v][0], neighbors[v][1]);
      for (int i = 0; i < k; i++) {
        if (degree[neighbors[v][i]] <= 2) stack.push_back(neighbors[v][i]);
      }
    }
    if ((int)order.size() < n) return;
    for (int v = 0; v < n; v++) {
      for (const int u : neighbors[v]) {
        if (u >= 0 && (parent[v] < 0 || position[u] < position[parent[v]])) parent[v] = u;
      }
    }
  }
};
