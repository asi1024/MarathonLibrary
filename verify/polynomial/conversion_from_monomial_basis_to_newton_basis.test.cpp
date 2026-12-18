#define PROBLEM "https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/newton_basis.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> f(n), p(n);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  for (mint& x : p) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> b = ToNewtonBasis(f, p);
  for (int i = 0; i < n; i++) out << b[i].val() << (i + 1 < n ? ' ' : '\n');
  if (n == 0) out << '\n';
}
