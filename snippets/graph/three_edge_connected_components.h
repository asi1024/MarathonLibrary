#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>


// Three-edge-connected components of an undirected graph in O(n + m): Tsin's path absorption in
// one DFS, without recursion. g[v] lists the neighbours of v as int; parallel edges and self-loops
// are allowed. Returns {count, ids}: ids[v] in [0, count) is the component of v.
template <class G>
std::pair<int, std::vector<int>> ThreeEdgeConnectedComponents(const G& g) {
  const int n = g.size();
  // [in[v], out[v]): the preorder indices of the subtree of v. A vertex absorbed into v joins its
  // group; deg[v]: the edges from the group of v to proper ancestors, apart from the tree edge.
  // path[v]: the next group on the path of v, a tree path of groups that may still be absorbed.
  // low[v]: the lowlink of v, but n while no edge goes up from its subtree.
  std::vector<int> in(n, -1), out(n), low(n, n), deg(n), path(n, -1), group(n), order;
  std::iota(group.begin(), group.end(), 0);
  order.reserve(n);
  // A frame of v: its entries left to scan, and its parent until one edge to it has been skipped.
  struct Frame { decltype(g[0].begin()) it, end; int v, skip; };
  std::vector<Frame> stack;
  const auto absorb = [&](int v, int u) { group[u] = v, deg[v] += deg[u]; };
  for (int root = 0; root < n; root++) {
    if (in[root] >= 0) continue;
    in[root] = order.size();
    order.push_back(root);
    stack.push_back({g[root].begin(), g[root].end(), root, -1});
    while (true) {
      Frame& f = stack.back();
      const int v = f.v;
      if (f.it != f.end) {
        const int u = *f.it++;
        if (u == v) continue;
        if (u == f.skip) {
          f.skip = -1;
        } else if (in[u] < 0) {
          in[u] = order.size();
          order.push_back(u);
          stack.push_back({g[u].begin(), g[u].end(), u, v});
        } else if (in[u] < in[v]) {
          deg[v]++;
          low[v] = std::min(low[v], in[u]);
        } else {  // an edge up from a descendant u: absorb the path down to u
          deg[v]--;
          int w = path[v];
          for (; w >= 0 && in[w] <= in[u] && in[u] < out[w]; w = path[w]) absorb(v, w);
          path[v] = w;
        }
        continue;
      }
      out[v] = order.size();
      stack.pop_back();
      if (stack.empty()) break;
      const int p = stack.back().v;
      int u = v;
      if (path[u] < 0 && deg[u] <= 1) {  // the group of u is a component: a bridge or a cut pair
        deg[p] += deg[u];
        low[p] = std::min(low[p], low[u]);
        continue;
      }
      if (deg[u] == 0) u = path[u];  // the group of u is a component, cut off by two tree edges
      if (low[u] < low[p]) {
        low[p] = low[u];
        std::swap(u, path[p]);
      }
      for (; u >= 0; u = path[u]) absorb(p, u);
    }
  }
  std::vector<int> ids(n);
  int count = 0;
  for (const int v : order) ids[v] = group[v] == v ? count++ : ids[group[v]];
  return {count, ids};
}
