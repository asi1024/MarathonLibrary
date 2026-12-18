#define PROBLEM "https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum"

#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/static_top_tree.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// In a Path, x -> a x + b composes the edges from the top to the bottom, sum is the sum of
// P(top, w) over its vertices w and size their number. A Point has sum and size from the vertex
// above it.
struct Dp {
  struct Path {
    mint a, b, sum, size;
  };
  struct Point {
    mint sum, size;
  };
  std::vector<mint> value, mul, add;  // a_v; b_e and c_e

  Point Identity() { return {0, 0}; }
  Point Rake(const Point& x, const Point& y) { return {x.sum + y.sum, x.size + y.size}; }
  Point AddEdge(const Path& x, int e) { return {mul[e] * x.sum + add[e] * x.size, x.size}; }
  Path AddVertex(const Point& x, int v) { return {1, 0, value[v] + x.sum, x.size + 1}; }
  Path Compress(const Path& x, const Path& y, int e) {
    const mint a = x.a * mul[e], b = x.a * add[e] + x.b;  // from the top of x to the top of y
    return {a * y.a, a * y.b + b, x.sum + a * y.sum + b * y.size, x.size + y.size};
  }
};

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  Dp dp{std::vector<mint>(n), std::vector<mint>(n - 1), std::vector<mint>(n - 1)};
  for (int v = 0; v < n; v++) {
    int a;
    in >> a;
    dp.value[v] = mint::raw(a);
  }
  std::vector<std::pair<int, int>> ends(n - 1);
  std::vector<std::pair<int, std::pair<int, int>>> edges(2 * (n - 1));
  for (int e = 0; e < n - 1; e++) {
    int u, v, b, c;
    in >> u >> v >> b >> c;
    dp.mul[e] = mint::raw(b);
    dp.add[e] = mint::raw(c);
    ends[e] = {u, v};
    edges[2 * e] = {u, {v, e}};
    edges[2 * e + 1] = {v, {u, e}};
  }
  StaticTopTree<Dp, true> tree(CsrGraph<std::pair<int, int>>(n, edges), 0, std::move(dp));
  for (int i = 0; i < q; i++) {
    int t, r;
    in >> t;
    if (t == 0) {
      int w, x;
      in >> w >> x >> r;
      tree.dp.value[w] = mint::raw(x);
      tree.Update(w);
    } else {
      int e, y, z;
      in >> e >> y >> z >> r;
      tree.dp.mul[e] = mint::raw(y);
      tree.dp.add[e] = mint::raw(z);
      const auto [u, v] = ends[e];
      tree.Update(tree.parent[u] == v ? u : v);
    }
    out << tree.Prod(r).sum.val() << '\n';
  }
}
