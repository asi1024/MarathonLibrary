#define PROBLEM "https://judge.yosupo.jp/problem/binomial_coefficient"

#include <cstdint>

#include "snippets/enumerative_combinatorics/binomial_coefficient.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  uint32_t m;
  in >> t >> m;
  const BinomialCoefficient binom(m);
  for (int i = 0; i < t; i++) {
    uint64_t n, k;
    in >> n >> k;
    out << binom.Get(n, k) << '\n';
  }
}
