#define PROBLEM "https://judge.yosupo.jp/problem/vertex_set_path_composite"

#include <atcoder/modint>
#include <atcoder/segtree>

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/heavy_light_decomposition.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// x -> a x + b
struct Affine {
  mint a, b;
};

// g after f, and f after g for the ranges the path runs through backwards
Affine op(Affine f, Affine g) { return {g.a * f.a, g.a * f.b + g.b}; }
Affine reversed_op(Affine f, Affine g) { return op(g, f); }
Affine e() { return {1, 0}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<Affine> f(n);
  for (int i = 0; i < n; i++) {
    int a, b;
    in >> a >> b;
    f[i] = {a, b};
  }
  std::vector<std::pair<int, int>> edges(2 * (n - 1));
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    in >> u >> v;
    edges[2 * i] = {u, v};
    edges[2 * i + 1] = {v, u};
  }
  const HeavyLightDecomposition hld(CsrGraph<int>(n, edges), 0);
  std::vector<Affine> by_position(n);
  for (int v = 0; v < n; v++) by_position[hld.in[v]] = f[v];
  atcoder::segtree<Affine, op, e> seg(by_position);
  atcoder::segtree<Affine, reversed_op, e> reversed_seg(by_position);
  for (int i = 0; i < q; i++) {
    int t, u, v, x;
    in >> t >> u >> v >> x;
    if (t == 0) {
      seg.set(hld.in[u], {v, x});
      reversed_seg.set(hld.in[u], {v, x});
    } else {
      Affine g = e();
      hld.Path(u, v, [&](int l, int r, bool reversed) {
        g = op(g, reversed ? reversed_seg.prod(l, r) : seg.prod(l, r));
      });
      out << (g.a * x + g.b).val() << '\n';
    }
  }
}
