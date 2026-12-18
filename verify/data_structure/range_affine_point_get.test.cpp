#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_point_get"

#include <atcoder/lazysegtree>
#include <atcoder/modint>

#include <vector>

#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// x -> b x + c
struct F {
  mint b, c;
};

// Only the leaves are read, so the inner nodes need not hold anything.
mint op(mint, mint) { return 0; }
mint e() { return 0; }
mint mapping(F f, mint x) { return f.b * x + f.c; }
// f after g
F composition(F f, F g) { return {f.b * g.b, f.b * g.c + f.c}; }
F id() { return {1, 0}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<mint> a(n);
  for (int i = 0; i < n; i++) {
    int x;
    in >> x;
    a[i] = x;
  }
  atcoder::lazy_segtree<mint, op, e, F, mapping, composition, id> seg(a);
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t == 0) {
      int l, r, b, c;
      in >> l >> r >> b >> c;
      seg.apply(l, r, {b, c});
    } else {
      int p;
      in >> p;
      out << seg.get(p).val() << '\n';
    }
  }
}
