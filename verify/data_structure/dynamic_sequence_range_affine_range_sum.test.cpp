#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum"

#include <vector>

#include <atcoder/modint>

#include "snippets/data_structure/implicit_treap.h"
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
  ImplicitTreap<S, op, e, F, mapping, composition, id> treap(a);
  treap.nodes.reserve(n + q + 1);
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t == 0) {
      int p;
      unsigned x;
      in >> p >> x;
      treap.Insert(p, {mint::raw(x), 1});
    } else if (t == 1) {
      int p;
      in >> p;
      treap.Erase(p);
    } else {
      int l, r;
      in >> l >> r;
      if (t == 2) {
        treap.Reverse(l, r);
      } else if (t == 3) {
        unsigned b, c;
        in >> b >> c;
        treap.Apply(l, r, {mint::raw(b), mint::raw(c)});
      } else {
        out << treap.Prod(l, r).sum.val() << '\n';
      }
    }
  }
}
