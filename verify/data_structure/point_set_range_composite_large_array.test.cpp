#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite_large_array"

#include <atcoder/modint>
#include <atcoder/segtree>

#include <algorithm>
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
  std::vector<int> t(q), a(q), b(q), c(q);
  std::vector<int> xs;
  for (int i = 0; i < q; i++) {
    in >> t[i] >> a[i] >> b[i] >> c[i];
    if (t[i] == 0) xs.push_back(a[i]);
  }
  // Only the positions ever set can differ from the identity.
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  auto index = [&](int x) { return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin(); };
  atcoder::segtree<Affine, op, e> seg(xs.size());
  for (int i = 0; i < q; i++) {
    if (t[i] == 0) {
      seg.set(index(a[i]), {b[i], c[i]});
    } else {
      const Affine g = seg.prod(index(a[i]), index(b[i]));
      out << (g.a * c[i] + g.b).val() << '\n';
    }
  }
}
