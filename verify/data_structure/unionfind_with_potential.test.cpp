#define PROBLEM "https://judge.yosupo.jp/problem/unionfind_with_potential"

#include <atcoder/modint>

#include "snippets/data_structure/potentialized_union_find.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

mint op(mint a, mint b) { return a + b; }
mint e() { return 0; }
mint inv(mint a) { return -a; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  PotentializedUnionFind<mint, op, e, inv> uf(n);
  for (int i = 0; i < q; i++) {
    int t, u, v;
    in >> t >> u >> v;
    if (t == 0) {
      int x;
      in >> x;
      out << uf.Unite(u, v, x) << '\n';
    } else if (uf.Same(u, v)) {
      out << uf.Diff(u, v).val() << '\n';
    } else {
      out << -1 << '\n';
    }
  }
}
