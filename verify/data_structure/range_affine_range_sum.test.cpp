#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum"

#include <atcoder/lazysegtree>
#include <atcoder/modint>

#include <vector>

#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

struct S {
  mint sum, len;
};

// x -> b x + c
struct F {
  mint b, c;
};

S op(S x, S y) { return {x.sum + y.sum, x.len + y.len}; }
S e() { return {0, 0}; }
S mapping(F f, S x) { return {f.b * x.sum + f.c * x.len, x.len}; }
// f after g
F composition(F f, F g) { return {f.b * g.b, f.b * g.c + f.c}; }
F id() { return {1, 0}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<S> a(n);
  for (int i = 0; i < n; i++) {
    int x;
    in >> x;
    a[i] = {x, 1};
  }
  atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(a);
  for (int i = 0; i < q; i++) {
    int t, l, r;
    in >> t >> l >> r;
    if (t == 0) {
      int b, c;
      in >> b >> c;
      seg.apply(l, r, {b, c});
    } else {
      out << seg.prod(l, r).sum.val() << '\n';
    }
  }
}
