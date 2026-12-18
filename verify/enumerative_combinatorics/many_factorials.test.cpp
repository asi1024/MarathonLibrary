#define PROBLEM "https://judge.yosupo.jp/problem/many_factorials"

#include <cstdint>

#include <atcoder/modint>

#include "snippets/enumerative_combinatorics/large_factorial.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  const LargeFactorial<mint> f(11);
  while (t--) {
    uint32_t n;
    in >> n;
    out << f.Factorial(n).val() << '\n';
  }
}
