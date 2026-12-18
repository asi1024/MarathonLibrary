#define PROBLEM "https://judge.yosupo.jp/problem/gcd_of_gaussian_integers"

#include "snippets/number_theory/gaussian_integer.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  for (int i = 0; i < t; i++) {
    long long a1, b1, a2, b2;
    in >> a1 >> b1 >> a2 >> b2;
    const GaussianInteger g = GaussianGcd({a1, b1}, {a2, b2});
    out << g.re << ' ' << g.im << '\n';
  }
}
