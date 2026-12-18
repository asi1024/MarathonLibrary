#define PROBLEM "https://judge.yosupo.jp/problem/inv_of_polynomials"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/polynomial_gcd.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// a f + b g = gcd(f, g) with deg a < deg g: the inverse is a when the gcd is 1.
int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<mint> f(n), g(m);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  for (mint& x : g) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const auto [d, a, b] = PolynomialGcd(f, g);
  if (d.size() != 1) {
    out << -1 << '\n';
    return 0;
  }
  out << a.size() << '\n';
  for (size_t i = 0; i < a.size(); i++) out << a[i].val() << (i + 1 < a.size() ? ' ' : '\n');
  if (a.empty()) out << '\n';
}
