#define PROBLEM "https://judge.yosupo.jp/problem/division_of_polynomials"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/polynomial_division.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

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
  auto [q, r] = PolynomialDivMod(f, g);
  while (!q.empty() && q.back() == 0) q.pop_back();
  while (!r.empty() && r.back() == 0) r.pop_back();
  out << q.size() << ' ' << r.size() << '\n';
  for (size_t i = 0; i < q.size(); i++) out << q[i].val() << (i + 1 < q.size() ? ' ' : '\n');
  if (q.empty()) out << '\n';
  for (size_t i = 0; i < r.size(); i++) out << r[i].val() << (i + 1 < r.size() ? ' ' : '\n');
  if (r.empty()) out << '\n';
}
