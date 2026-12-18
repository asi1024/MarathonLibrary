#define PROBLEM "https://judge.yosupo.jp/problem/rational_approximation"

#include "snippets/number_theory/stern_brocot.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  for (int i = 0; i < t; i++) {
    long long n, x, y;
    in >> n >> x >> y;
    const auto [a, b, c, d] = BestRationalApproximation(n, x, y);
    out << a << ' ' << b << ' ' << c << ' ' << d << '\n';
  }
}
