#pragma once

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <numeric>
#include <vector>

#include "snippets/number_theory/is_prime.h"
#include "snippets/number_theory/montgomery64.h"


// A divisor of n strictly between 1 and n, for n composite with no prime factor below 41, by
// Pollard's rho with Brent's cycle finding, in expected O(n^(1/4)) Montgomery products: one gcd
// per 128 steps, on the product of the differences.
inline uint64_t PollardRho(uint64_t n) {
  constexpr int M = 128;
  const Montgomery64 mg(n);
  // x -> x^2 + c on Montgomery forms, which is x -> x^2 + c R^-1 on the values.
  for (uint64_t c = 1;; c++) {
    auto f = [&](uint64_t x) { return mg.Add(mg.Mul(x, x), c); };
    uint64_t x, y = 0, saved, q = 1, g = 1;  // q: the product, any unit to start with
    for (int r = 1; g == 1; r *= 2) {
      x = y;
      for (int i = 0; i < r; i++) y = f(y);
      for (int k = 0; k < r && g == 1; k += M) {
        saved = y;
        for (int i = 0; i < std::min(M, r - k); i++) y = f(y), q = mg.Mul(q, mg.Sub(x, y));
        g = std::gcd(q, n);
      }
    }
    // Every factor of n in the last batch: its differences again, one by one.
    if (g == n) {
      do {
        saved = f(saved);
        g = std::gcd(x > saved ? x - saved : saved - x, n);
      } while (g == 1);
    }
    if (g != n) return g;
  }
}

// The prime factors of n >= 1 with multiplicity, in ascending order: trial division up to 37, then
// IsPrime and PollardRho, in expected O(n^(1/4)) Montgomery products.
inline std::vector<uint64_t> Factorize(uint64_t n) {
  std::vector<uint64_t> factors;
  for (uint64_t p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
    for (; n % p == 0; n /= p) factors.push_back(p);
  }
  auto split = [&](auto&& self, uint64_t m) -> void {
    if (m == 1) return;
    if (IsPrime(m)) {
      factors.push_back(m);
      return;
    }
    const uint64_t d = PollardRho(m);
    self(self, d), self(self, m / d);
  };
  split(split, n);
  std::sort(factors.begin(), factors.end());
  return factors;
}
