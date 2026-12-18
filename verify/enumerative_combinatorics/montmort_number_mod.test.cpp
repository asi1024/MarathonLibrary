#define PROBLEM "https://judge.yosupo.jp/problem/montmort_number_mod"

#include <cstdint>

#include "verify/common/fast_io.h"

// The derangements D_k = k D_(k - 1) + (-1)^k from D_0 = 1, mod m: k D_(k - 1) < 1e6 m fits in
// 64 bits.
int main() {
  FastInput in;
  FastOutput out;
  int n;
  uint64_t m;
  in >> n >> m;
  uint64_t d = 1;
  for (int k = 1; k <= n; k++) {
    d = (d * k + (k % 2 ? m - 1 : 1)) % m;
    out << d << (k < n ? ' ' : '\n');
  }
}
