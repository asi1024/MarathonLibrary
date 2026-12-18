#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum_large_array"

#include <atcoder/lazysegtree>
#include <atcoder/modint>

#include <algorithm>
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
  std::vector<int> t(q), l(q), r(q), b(q), c(q);
  std::vector<int> xs;
  for (int i = 0; i < q; i++) {
    in >> t[i] >> l[i] >> r[i];
    if (t[i] == 0) in >> b[i] >> c[i];
    xs.push_back(l[i]);
    xs.push_back(r[i]);
  }
  // Leaf i is the block [xs[i], xs[i + 1]), which no query splits.
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  auto index = [&](int x) { return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin(); };
  std::vector<S> blocks(xs.size() - 1);
  for (int i = 0; i + 1 < (int)xs.size(); i++) blocks[i] = {0, xs[i + 1] - xs[i]};
  atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg(blocks);
  for (int i = 0; i < q; i++) {
    if (t[i] == 0) {
      seg.apply(index(l[i]), index(r[i]), {b[i], c[i]});
    } else {
      out << seg.prod(index(l[i]), index(r[i])).sum.val() << '\n';
    }
  }
}
