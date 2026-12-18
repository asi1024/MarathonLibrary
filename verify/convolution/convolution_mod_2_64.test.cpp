#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod_2_64"

#include <cstdint>
#include <vector>

#include "snippets/convolution/convolution_arbitrary_mod.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<uint64_t> a(n), b(m);
  for (auto& x : a) in >> x;
  for (auto& x : b) in >> x;
  // The exact values are below 2^19 2^64 2^64 = 2^147, so five primes are enough.
  const auto c = ConvolutionArbitraryMod<5>(a, b);
  for (int i = 0; i < n + m - 1; i++) out << c[i] << (i + 2 == n + m ? '\n' : ' ');
}
