#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite"

#include <atcoder/modint>
#include <atcoder/segtree>

#include <vector>

#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// x -> a x + b
struct Affine {
  mint a, b;
};

// g after f
Affine op(Affine f, Affine g) { return {g.a * f.a, g.a * f.b + g.b}; }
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
  atcoder::segtree<Affine, op, e> seg(f);
  for (int i = 0; i < q; i++) {
    int t, a, b, c;
    in >> t >> a >> b >> c;
    if (t == 0) {
      seg.set(a, {b, c});
    } else {
      const Affine g = seg.prod(a, b);
      out << (g.a * c + g.b).val() << '\n';
    }
  }
}
