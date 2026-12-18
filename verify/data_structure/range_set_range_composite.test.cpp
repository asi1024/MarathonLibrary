#define PROBLEM "https://judge.yosupo.jp/problem/range_set_range_composite"

#include <atcoder/lazysegtree>
#include <atcoder/modint>

#include <bit>
#include <vector>

#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// x -> a x + b
struct Affine {
  mint a, b;
};

// g after f
Affine compose(Affine f, Affine g) { return {g.a * f.a, g.a * f.b + g.b}; }

struct S {
  Affine f;
  int len;
};

// A function to set is the start f of its powers: powers[f + k] is it to the 2^k.
std::vector<Affine> powers;

S op(S x, S y) { return {compose(x.f, y.f), x.len + y.len}; }
S e() { return {{1, 0}, 0}; }
// A mapped node lies inside [0, n), so its length is a power of two.
S mapping(int f, S x) {
  if (f < 0) return x;
  return {powers[f + std::countr_zero(unsigned(x.len))], x.len};
}
int composition(int f, int g) { return f < 0 ? g : f; }
int id() { return -1; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<S> f(n);
  for (int i = 0; i < n; i++) {
    int a, b;
    in >> a >> b;
    f[i] = {{a, b}, 1};
  }
  atcoder::lazy_segtree<S, op, e, int, mapping, composition, id> seg(f);
  for (int i = 0; i < q; i++) {
    int t, l, r, a, b;
    in >> t >> l >> r >> a;
    if (t == 0) {
      in >> b;
      const int start = powers.size();
      powers.push_back({a, b});
      for (int len = 2; len <= r - l; len *= 2) {
        powers.push_back(compose(powers.back(), powers.back()));
      }
      seg.apply(l, r, start);
    } else {
      const Affine g = seg.prod(l, r).f;
      out << (g.a * a + g.b).val() << '\n';
    }
  }
}
