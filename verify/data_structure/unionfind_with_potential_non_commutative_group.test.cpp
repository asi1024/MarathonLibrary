#define PROBLEM "https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group"

#include <array>

#include <atcoder/modint>

#include "snippets/data_structure/potentialized_union_find.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;
using Matrix = std::array<mint, 4>;  // {x00, x01, x10, x11}, with determinant 1

Matrix op(Matrix a, Matrix b) {
  return {a[0] * b[0] + a[1] * b[2], a[0] * b[1] + a[1] * b[3],
          a[2] * b[0] + a[3] * b[2], a[2] * b[1] + a[3] * b[3]};
}
Matrix e() { return {1, 0, 0, 1}; }
Matrix inv(Matrix a) { return {a[3], -a[1], -a[2], a[0]}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  PotentializedUnionFind<Matrix, op, e, inv> uf(n);
  for (int i = 0; i < q; i++) {
    int t, u, v;
    in >> t >> u >> v;
    if (t == 0) {
      Matrix x;
      for (mint& c : x) {
        int value;
        in >> value;
        c = value;
      }
      out << uf.Unite(u, v, x) << '\n';
    } else if (uf.Same(u, v)) {
      const Matrix x = uf.Diff(u, v);
      out << x[0].val() << ' ' << x[1].val() << ' ' << x[2].val() << ' ' << x[3].val() << '\n';
    } else {
      out << -1 << '\n';
    }
  }
}
