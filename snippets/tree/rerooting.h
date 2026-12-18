#pragma once

#include <ranges>
#include <vector>


// A DP over a tree for every root, in O(n) operations. Dp says what the parts of the tree are and
// how they combine (the same as for StaticTopTree, without Compress). Rake commutes and is
// associative. An entry of g[v] is {head, edge id}. Returns result: result[r] is the whole tree
// rooted at r.
//
// Example: the sum of the distances from each vertex to all the others.
//
//   struct Dp {
//     struct Path { long long sum; int size; };  // a subtree, seen from its root
//     using Point = Path;  // subtrees hanging by their edges from a vertex, without the vertex
//     std::vector<long long> cost;  // cost[e]: the length of edge e
//
//     // no subtrees
//     Point Identity() { return {0, 0}; }
//     // x and y from the same vertex
//     Point Rake(Point x, Point y) { return {x.sum + y.sum, x.size + y.size}; }
//     // x hanging by edge e from its root
//     Point AddEdge(Path x, int e) { return {x.sum + cost[e] * x.size, x.size}; }
//     // vertex v with x hanging from it
//     Path AddVertex(Point x, int v) { return {x.sum, x.size + 1}; }
//   };
//
//   auto result = Rerooting(g, Dp{cost});  // std::vector<std::vector<std::pair<int, int>>> g
//   long long sum = result[r].sum;

template <class G, class Dp>
std::vector<typename Dp::Path> Rerooting(const G& g, Dp dp) {
  using Point = typename Dp::Point;
  const int n = g.size();
  std::vector<int> order{0}, parent(n, -1), up(n);  // BFS order from 0, edges to the parents
  order.reserve(n);
  for (int i = 0; i < n; i++) {
    const int v = order[i];
    for (const auto& [u, e] : g[v]) {
      if (u == parent[v]) continue;
      parent[u] = v;
      up[u] = e;
      order.push_back(u);
    }
  }
  // sub[v] is the subtree of v hanging from its parent, out[v] the rest of the tree hanging from v.
  // Bottom-up, out[v] gathers the children of v first.
  std::vector<Point> sub(n), out(n, dp.Identity());
  for (int i = n - 1; i > 0; i--) {
    const int v = order[i];
    sub[v] = dp.AddEdge(dp.AddVertex(out[v], v), up[v]);
    out[parent[v]] = dp.Rake(out[parent[v]], sub[v]);
  }
  // Top-down, v rakes the rest of the tree with its children from the left, keeping the prefixes
  // in out of the children, then from the right, to leave out each child in turn.
  std::vector<typename Dp::Path> result(n);
  out[0] = dp.Identity();
  for (const int v : order) {
    Point x = out[v];
    for (const auto& [u, e] : g[v]) {
      if (u == parent[v]) continue;
      out[u] = x;
      x = dp.Rake(x, sub[u]);
    }
    result[v] = dp.AddVertex(x, v);
    x = dp.Identity();
    for (const auto& [u, e] : g[v] | std::views::reverse) {
      if (u == parent[v]) continue;
      out[u] = dp.AddEdge(dp.AddVertex(dp.Rake(out[u], x), v), e);
      x = dp.Rake(sub[u], x);
    }
  }
  return result;
}
