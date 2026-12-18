#define PROBLEM "https://judge.yosupo.jp/problem/factorization_of_polynomials"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/polynomial_factorization.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint;

int main() {
  FastInput in;
  FastOutput out;
  int n, p;
  in >> n >> p;
  mint::set_mod(p);
  std::vector<mint> f(n + 1);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const auto factors = PolynomialFactorization(f);
  out << factors.size() << '\n';
  for (const auto& [g, e] : factors) {
    out << e << ' ' << g.size() - 1;
    for (const mint& x : g) out << ' ' << x.val();
    out << '\n';
  }
}
