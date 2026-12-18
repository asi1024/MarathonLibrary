#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_multiplicative_function_large"

#include <cstdint>

#include <atcoder/modint>

#include "snippets/number_theory/multiplicative_sum.h"
#include "verify/common/fast_io.h"

using mint = atcoder::static_modint<469762049>;

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    int64_t n;
    int x, y;
    in >> n >> x >> y;
    const mint a = x, b = y;  // f(p^e) = a e + b p
    const MultiplicativeSum<mint> sum(n, {a, b});
    out << sum.Sum([&](int64_t p, int e) { return a * e + b * p; }).val() << '\n';
  }
}
