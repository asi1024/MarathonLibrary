#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_root_finding"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/polynomial_roots.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> f(n + 1);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> roots = PolynomialRoots(f);
  out << roots.size() << '\n';
  for (size_t i = 0; i < roots.size(); i++) {
    out << roots[i].val() << (i + 1 < roots.size() ? ' ' : '\n');
  }
  if (roots.empty()) out << '\n';
}
