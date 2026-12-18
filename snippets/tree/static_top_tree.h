#pragma once

#include <array>
#include <optional>
#include <utility>
#include <vector>


// A DP over a tree that is redone in O(log n) operations after the data of a vertex or an edge
// changes: a static top tree, heavy paths and light children halved by weight, of depth O(log n).
// Dp says what the parts of the tree are and how they combine. Rake commutes, and Rake and Compress
// are associative. An entry of g[v] is {head, edge id}. With ANY_ROOT, Prod(r) gives the tree
// rooted at any r in O(log n) operations; it needs Dp to treat each edge the same in both
// directions.
//
// Example: the sum of the distances from any vertex to all the others, as edge lengths change.
//
//   struct Dp {
//     // a path from its top vertex down, with subtrees hanging from it; sum is from the top
//     struct Path { long long sum, length; int size; };
//     // subtrees hanging by their edges from a vertex, without the vertex
//     struct Point { long long sum; int size; };
//     std::vector<long long> cost;  // cost[e]: the length of edge e
//
//     // no subtrees
//     Point Identity() { return {0, 0}; }
//     // x and y from the same vertex
//     Point Rake(Point x, Point y) { return {x.sum + y.sum, x.size + y.size}; }
//     // x hanging by edge e from its top
//     Point AddEdge(Path x, int e) { return {x.sum + cost[e] * x.size, x.size}; }
//     // vertex v with x hanging from it
//     Path AddVertex(Point x, int v) { return {x.sum, 0, x.size + 1}; }
//     // x above y, by edge e from x's bottom
//     Path Compress(Path x, Path y, int e) {
//       const long long d = x.length + cost[e];  // from the top of x to the top of y
//       return {x.sum + y.sum + d * y.size, d + y.length, x.size + y.size};
//     }
//   };
//
//   // std::vector<std::vector<std::pair<int, int>>> g; StaticTopTree<Dp> if the root stays 0
//   StaticTopTree<Dp, true> t(g, 0, Dp{cost});
//   t.dp.cost[e] = c;                    // the edge e = (u, v)
//   t.Update(t.parent[u] == v ? u : v);  // its lower end; after a change to vertex v, Update(v)
//   long long sum = t.Prod(r).sum;       // t.Prod() for the root 0

template <class Dp, bool ANY_ROOT = false>
class StaticTopTree {
public:
  using Path = typename Dp::Path;
  using Point = typename Dp::Point;
  enum { VERTEX, COMPRESS, RAKE, ADD_EDGE };

  // left is the upper Path of a COMPRESS, the Point of a VERTEX (-1 for none) and the Path of an
  // ADD_EDGE. id is the vertex of a VERTEX and the edge of a COMPRESS or an ADD_EDGE.
  struct Node {
    int parent, left, right, id, type;
  };

  Dp dp;
  std::vector<int> parent, leaf;  // parent[root] = -1; leaf[v] is the VERTEX node of v
  std::vector<Node> nodes;        // nodes[0] is the root
  std::vector<Path> path, rev;    // rev, kept with ANY_ROOT, is path read from the bottom up
  std::vector<Point> point;

  template <class G>
  StaticTopTree(const G& g, int root, Dp dp)
      : dp(std::move(dp)), parent(g.size(), -1), leaf(g.size()) {
    const int n = g.size();
    // BFS order, edges to the parents, subtree sizes and heavy children.
    std::vector<int> order{root}, up(n), size(n, 1), heavy(n, -1);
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
    for (int i = n - 1; i > 0; i--) {
      const int v = order[i], p = parent[v];
      size[p] += size[v];
      if (heavy[p] < 0 || size[v] > size[heavy[p]]) heavy[p] = v;
    }
    // The lists that nodes are built from: a heavy path, weighted by each vertex with its light
    // subtrees, or the light children of a vertex, by their sizes. pre has the prefix sums.
    std::vector<int> list, pre{0};
    auto append = [&](int v, int w) {
      list.push_back(v);
      pre.push_back(pre.back() + w);
    };
    // {k, l, r}: node k is still to build from list[l, r) as a COMPRESS or a RAKE, as its type
    // says, and becomes a VERTEX or an ADD_EDGE if r - l = 1.
    std::vector<std::array<int, 3>> stack;
    auto make = [&](int p, int type, int l, int r) {
      nodes.push_back({p, -1, -1, -1, type});
      stack.push_back({int(nodes.size()) - 1, l, r});
      return int(nodes.size()) - 1;
    };
    auto heavy_path = [&](int p, int v) {
      const int l = list.size();
      for (; v >= 0; v = heavy[v]) append(v, size[v] - (heavy[v] < 0 ? 0 : size[heavy[v]]));
      return make(p, COMPRESS, l, list.size());
    };
    nodes.reserve(3 * n);  // there are fewer, so that references to nodes stay valid
    heavy_path(-1, root);
    while (!stack.empty()) {
      const auto [k, l, r] = stack.back();
      stack.pop_back();
      Node& t = nodes[k];
      if (r - l > 1) {
        // Halve by weight: element i goes to the left iff its middle is before that of all.
        int m = l + 1;
        while (pre[m] + pre[m + 1] < pre[l] + pre[r]) m++;
        if (t.type == COMPRESS) t.id = up[list[m]];
        t.left = make(k, t.type, l, m);
        t.right = make(k, t.type, m, r);
      } else if (t.type == COMPRESS) {
        const int v = list[l], begin = list.size();
        t.type = VERTEX;
        t.id = v;
        leaf[v] = k;
        for (const auto& [u, e] : g[v]) {
          if (u != parent[v] && u != heavy[v]) append(u, size[u]);
        }
        if (int(list.size()) > begin) t.left = make(k, RAKE, begin, list.size());
      } else {
        t.type = ADD_EDGE;
        t.id = up[list[l]];
        t.left = heavy_path(k, list[l]);
      }
    }
    path.resize(nodes.size());
    point.resize(nodes.size());
    if constexpr (ANY_ROOT) rev.resize(nodes.size());
    for (int k = nodes.size() - 1; k >= 0; k--) Pull(k);
  }

  // After the data of v or of the edge from v to its parent changes.
  void Update(int v) {
    for (int k = leaf[v]; k >= 0; k = nodes[k].parent) Pull(k);
  }

  // The tree as a Path from root.
  const Path& Prod() const { return path[0]; }

  // The tree rooted at r, as the Path from r to root with everything else hanging from it. Up the
  // top tree from the VERTEX of r, each heavy path on the way is entered at a vertex v: the part
  // above v, read upwards, goes on with the Path, and the part below v hangs from v.
  Path Prod(int r) requires ANY_ROOT {
    std::optional<Path> result, above, below;
    int k = leaf[r], v = r, e = -1, above_edge = -1, below_edge = -1;
    Point light = nodes[k].left < 0 ? dp.Identity() : point[nodes[k].left];
    while (true) {
      int p = nodes[k].parent;
      for (; p >= 0 && nodes[p].type == COMPRESS; k = p, p = nodes[k].parent) {
        const Node& t = nodes[p];
        if (t.right == k) {
          if (!above) above_edge = t.id;
          above = above ? dp.Compress(*above, rev[t.left], t.id) : rev[t.left];
        } else {
          if (!below) below_edge = t.id;
          below = below ? dp.Compress(*below, path[t.right], t.id) : path[t.right];
        }
      }
      if (below) light = dp.Rake(light, dp.AddEdge(*below, below_edge));
      Path x = dp.AddVertex(light, v);
      if (above) x = dp.Compress(x, *above, above_edge);
      result = result ? dp.Compress(*result, x, e) : x;
      if (p < 0) return *result;
      // p is an ADD_EDGE: on to the vertex it hangs from, with the other light children.
      e = nodes[p].id;
      light = dp.Identity();
      for (k = p, p = nodes[k].parent; nodes[p].type == RAKE; k = p, p = nodes[k].parent) {
        light = dp.Rake(light, point[nodes[p].left ^ nodes[p].right ^ k]);
      }
      k = p;
      v = nodes[p].id;
      above.reset();
      below.reset();
    }
  }

  void Pull(int k) {
    const Node& t = nodes[k];
    if (t.type == VERTEX) {
      path[k] = dp.AddVertex(t.left < 0 ? dp.Identity() : point[t.left], t.id);
      if constexpr (ANY_ROOT) rev[k] = path[k];
    } else if (t.type == COMPRESS) {
      path[k] = dp.Compress(path[t.left], path[t.right], t.id);
      if constexpr (ANY_ROOT) rev[k] = dp.Compress(rev[t.right], rev[t.left], t.id);
    } else if (t.type == RAKE) {
      point[k] = dp.Rake(point[t.left], point[t.right]);
    } else {
      point[k] = dp.AddEdge(path[t.left], t.id);
    }
  }
};
