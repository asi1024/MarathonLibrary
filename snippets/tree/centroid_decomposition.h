#pragma once

#include <span>
#include <utility>
#include <vector>


// Centroid decomposition of a tree in O(n log n), without recursion; g[v] lists the neighbours of
// v as int. The component of a centroid c, c and the vertices below it in the centroid tree, is
// connected and has at most n >> level[c] vertices. Ancestors(v)[k] = {c, dist(c, v)} for the
// centroid c above v at level k, down to Ancestors(v)[level[v]] = {v, 0}.
//
// Example: mark vertices, and find the distance from a vertex to the nearest marked one.
//
//   CentroidDecomposition cd(g);
//   std::vector<int> nearest(n, 1e9);  // from c to a marked vertex of its component
//   for (auto [c, d] : cd.Ancestors(v)) nearest[c] = std::min(nearest[c], d);  // mark v
//   int result = 1e9;  // from u
//   for (auto [c, d] : cd.Ancestors(u)) result = std::min(result, nearest[c] + d);
//
// The path from u to v goes through the last centroid that they share; through one above it, the
// sum of the distances is larger. That is harmless to a minimum, but a sum over pairs has to
// subtract, at each c, the pairs that share the next centroid too.

class CentroidDecomposition {
public:
  std::vector<int> parent, level;  // parent[c]: the centroid one level up, or -1 at level 0
  std::vector<int> start;          // Ancestors(v) is anc[start[v], start[v + 1])
  std::vector<std::pair<int, int>> anc;

  template <class G>
  CentroidDecomposition(const G& g)
      : parent(g.size(), -1), level(g.size(), -1), start(g.size() + 1, 0) {
    const int n = g.size();
    // Rooted at 0: up[v] is the parent of v, and size[v] the number of vertices under v, itself
    // included, that are still in its component.
    std::vector<int> order{0}, up(n, -1), size(n, 1);
    order.reserve(n);
    for (int i = 0; i < n; i++) {
      const int v = order[i];
      for (const int u : g[v]) {
        if (u != up[v]) up[u] = v, order.push_back(u);
      }
    }
    for (int i = n - 1; i > 0; i--) size[up[order[i]]] += size[order[i]];
    // {the top vertex r of a component, the centroid above it}. Its centroid c is where the walk
    // from r down to a child with more than half the vertices stops; the vertices above c lose
    // size[c] of theirs, and r stays the top of what remains.
    std::vector<std::pair<int, int>> stack{{0, -1}};
    while (!stack.empty()) {
      const auto [r, p] = stack.back();
      stack.pop_back();
      int c = r;
      for (int next = r; next >= 0;) {
        c = next, next = -1;
        for (const int u : g[c]) {
          if (u != up[c] && level[u] < 0 && 2 * size[u] > size[r]) next = u;
        }
      }
      for (int v = c; v != r;) size[v = up[v]] -= size[c];
      parent[c] = p;
      level[c] = p < 0 ? 0 : level[p] + 1;
      for (const int u : g[c]) {
        if (u != up[c] && level[u] < 0) stack.push_back({u, c});
      }
      if (c != r) stack.push_back({r, c});
    }
    // A BFS from each centroid over its component: the vertices of greater level that it reaches.
    for (int v = 0; v < n; v++) start[v + 1] = start[v] + level[v] + 1;
    anc.resize(start[n]);
    std::vector<std::pair<int, int>> queue(n);  // {vertex, the one it was reached from}
    for (int c = 0; c < n; c++) {
      const int k = level[c];
      anc[start[c] + k] = {c, 0};
      queue[0] = {c, -1};
      for (int i = 0, end = 1; i < end; i++) {
        const auto [v, from] = queue[i];
        const int d = anc[start[v] + k].second + 1;
        for (const int u : g[v]) {
          if (u != from && level[u] > k) anc[start[u] + k] = {c, d}, queue[end++] = {u, v};
        }
      }
    }
  }

  inline std::span<const std::pair<int, int>> Ancestors(int v) const {
    return {anc.data() + start[v], anc.data() + start[v + 1]};
  }
};
