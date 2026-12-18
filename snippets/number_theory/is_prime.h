#pragma once

#include <bit>
#include <cstdint>
#include <initializer_list>

#include "snippets/number_theory/montgomery64.h"


// Whether n is prime, by trial division up to 37 and Miller-Rabin with bases that leave no strong
// pseudoprime: 2, 7, 61 below 2^32, and the seven of Jim Sinclair below 2^64. O(log n) Montgomery
// products per base.
inline bool IsPrime(uint64_t n) {
#pragma GCC unroll 12
  for (uint64_t p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
    if (n % p == 0) return n == p;
  }
  if (n < 41 * 41) return n > 1;
  const Montgomery64 mg(n);
  const int s = std::countr_zero(n - 1);
  const uint64_t d = (n - 1) >> s, one = mg.To(1), minus_one = n - one;
  // Whether n passes every base a: a = 0 mod n, a^d = 1, or a^(2^r d) = -1 for some r < s. The
  // powers a^d are computed side by side for their products to overlap.
  auto test = [&]<int K>(const uint64_t (&bases)[K]) {
    uint64_t a[K], x[K];
#pragma GCC unroll 7
    for (int j = 0; j < K; j++) a[j] = x[j] = mg.To(bases[j]);
    for (int b = std::bit_width(d) - 2; b >= 0; b--) {
#pragma GCC unroll 7
      for (int j = 0; j < K; j++) x[j] = mg.Mul(x[j], x[j]);
      if (d >> b & 1) {
#pragma GCC unroll 7
        for (int j = 0; j < K; j++) x[j] = mg.Mul(x[j], a[j]);
      }
    }
    for (int j = 0; j < K; j++) {
      if (a[j] == 0 || x[j] == one) continue;
      for (int r = 1; x[j] != minus_one; r++) {
        if (r == s) return false;
        x[j] = mg.Mul(x[j], x[j]);
      }
    }
    return true;
  };
  if (n < uint64_t(1) << 32) return test({2, 7, 61});
  return test({2, 325, 9375, 28178, 450775, 9780504, 1795265022});
}
