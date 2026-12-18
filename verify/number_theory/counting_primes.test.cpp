#define PROBLEM "https://judge.yosupo.jp/problem/counting_primes"

#include <cstdint>

#include "snippets/number_theory/count_primes.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int64_t n;
  in >> n;
  out << CountPrimes(n) << '\n';
}
