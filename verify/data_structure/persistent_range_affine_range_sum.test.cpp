#define PROBLEM "https://judge.yosupo.jp/problem/persistent_range_affine_range_sum"

#include <vector>

#include <atcoder/modint>

#include "snippets/data_structure/persistent_lazy_segment_tree.h"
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
    unsigned x;
    in >> x;
    a[i] = {mint::raw(x), 1};
  }
  PersistentLazySegmentTree<S, op, e, F, mapping, composition, id> tree;
  // An update makes at most 4 nodes per level.
  tree.nodes.reserve(2 * n + 4 * 18 * q);
  // roots[k + 1] is the version A_k.
  std::vector<int> roots(q + 1);
  roots[0] = tree.Build(a);
  for (int i = 0; i < q; i++) {
    int t, k;
    in >> t >> k;
    if (t == 0) {
      int l, r;
      unsigned b, c;
      in >> l >> r >> b >> c;
      roots[i + 1] = tree.Apply(roots[k + 1], l, r, {mint::raw(b), mint::raw(c)});
    } else if (t == 1) {
      int s, l, r;
      in >> s >> l >> r;
      roots[i + 1] = tree.Copy(roots[k + 1], roots[s + 1], l, r);
    } else {
      int l, r;
      in >> l >> r;
      out << tree.Prod(roots[k + 1], l, r).sum.val() << '\n';
    }
  }
}
