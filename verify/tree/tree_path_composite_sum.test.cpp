#define PROBLEM "https://judge.yosupo.jp/problem/tree_path_composite_sum"

#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/rerooting.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// sum is the sum of P(root, w) over the vertices w of a subtree and size their number; a Point
// has them from the vertex above it.
struct Dp {
  struct Path {
    mint sum, size;
  };
  using Point = Path;
  std::vector<mint> value, mul, add;  // a_v; b_e and c_e

  Point Identity() { return {0, 0}; }
  Point Rake(const Point& x, const Point& y) { return {x.sum + y.sum, x.size + y.size}; }
  Point AddEdge(const Path& x, int e) { return {mul[e] * x.sum + add[e] * x.size, x.size}; }
  Path AddVertex(const Point& x, int v) { return {value[v] + x.sum, x.size + 1}; }
};

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  Dp dp{std::vector<mint>(n), std::vector<mint>(n - 1), std::vector<mint>(n - 1)};
  for (int v = 0; v < n; v++) {
    int a;
    in >> a;
    dp.value[v] = mint::raw(a);
  }
  std::vector<std::pair<int, std::pair<int, int>>> edges(2 * (n - 1));
  for (int e = 0; e < n - 1; e++) {
    int u, v, b, c;
    in >> u >> v >> b >> c;
    dp.mul[e] = mint::raw(b);
    dp.add[e] = mint::raw(c);
    edges[2 * e] = {u, {v, e}};
    edges[2 * e + 1] = {v, {u, e}};
  }
  const auto result = Rerooting(CsrGraph<std::pair<int, int>>(n, edges), std::move(dp));
  for (int v = 0; v < n; v++) out << result[v].sum.val() << (v + 1 < n ? ' ' : '\n');
}
