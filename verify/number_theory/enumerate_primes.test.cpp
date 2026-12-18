#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_primes"

#include <cstdint>
#include <vector>

#include "snippets/number_theory/prime_sieve.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  uint32_t n, a, b;
  in >> n >> a >> b;
  uint32_t count = 0, wanted = b;  // the index of the next prime to print
  std::vector<uint32_t> printed;
  PrimeSieve(n, [&](uint32_t p) {
    if (count++ == wanted) printed.push_back(p), wanted += a;
  });
  out << count << ' ' << printed.size() << '\n';
  for (size_t i = 0; i < printed.size(); i++) {
    out << printed[i] << (i + 1 < printed.size() ? ' ' : '\n');
  }
}
