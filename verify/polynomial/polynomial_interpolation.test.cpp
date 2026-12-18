#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_interpolation"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/polynomial_interpolation.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> x(n), y(n);
  for (mint& v : x) {
    int a;
    in >> a;
    v = mint::raw(a);
  }
  for (mint& v : y) {
    int a;
    in >> a;
    v = mint::raw(a);
  }
  const std::vector<mint> f = PolynomialInterpolation(x, y);
  for (int i = 0; i < n; i++) out << f[i].val() << (i + 1 < n ? ' ' : '\n');
}
