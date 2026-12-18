#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/number_theory/factorize.h"
#include "snippets/number_theory/gaussian_integer.h"
#include "snippets/number_theory/montgomery64.h"


// {x, y} with x^2 + y^2 = p, for p = 2 or a prime p = 1 mod 4. With t^2 = -1 mod p, x + y i is
// gcd(p, t + i), and Euclid on (p, t) gives it as its first two remainders below sqrt(p).
inline std::pair<uint64_t, uint64_t> PrimeTwoSquareSum(uint64_t p) {
  if (p == 2) return {1, 1};
  // t = c^((p - 1) / 4) for c a non-residue, found among 2, 3, ...: c^((p - 1) / 2) = -1.
  const Montgomery64 mg(p);
  const uint64_t minus_one = p - mg.To(1);
  uint64_t t = 0;
  for (uint64_t c = 2; mg.Mul(t, t) != minus_one; c++) t = mg.Pow(mg.To(c), (p - 1) / 4);
  uint64_t a = p, b = mg.From(t);
  while ((unsigned __int128)b * b > p) a %= b, std::swap(a, b);
  return {b, a % b};
}

// All {a, b} with a, b >= 0 and a^2 + b^2 = n, in no particular order. The Gaussian integers of
// norm n are, up to a unit, the products of (1 + i)^e for 2^e, q^(e/2) for q^e with q = 3 mod 4
// (none if e is odd), and pi^k conj(pi)^(e-k) for p^e = (pi conj(pi))^e with p = 1 mod 4, for any
// k in [0, e]. Each is turned by a unit to a > 0, b >= 0, and also to a = 0, b > 0 if it can be.
inline std::vector<std::pair<long long, long long>> TwoSquareSum(uint64_t n) {
  if (n == 0) return {{0, 0}};
  const std::vector<uint64_t> factors = Factorize(n);
  GaussianInteger common = 1;  // the powers of 1 + i and of q
  std::vector<GaussianInteger> zs = {1};
  for (size_t i = 0, j = 0; i < factors.size(); i = j) {
    const uint64_t p = factors[i];
    while (j < factors.size() && factors[j] == p) j++;
    const int e = j - i;
    if (p == 2) {
      for (int k = 0; k < e; k++) common = common * GaussianInteger(1, 1);
    } else if (p % 4 == 3) {
      if (e % 2 == 1) return {};
      for (int k = 0; k < e / 2; k++) common = common * GaussianInteger(p);
    } else {
      const auto [x, y] = PrimeTwoSquareSum(p);
      std::vector<GaussianInteger> pw(e + 1, 1), cw(e + 1, 1);  // pi^k, conj(pi)^k
      for (int k = 1; k <= e; k++) pw[k] = pw[k - 1] * GaussianInteger(x, y), cw[k] = pw[k].Conj();
      std::vector<GaussianInteger> next;
      next.reserve(zs.size() * (e + 1));
      for (const auto& z : zs) {
        for (int k = 0; k <= e; k++) next.push_back(z * pw[k] * cw[e - k]);
      }
      zs = std::move(next);
    }
  }
  std::vector<std::pair<long long, long long>> result;
  for (auto z : zs) {
    z = z * common;
    while (z.re <= 0 || z.im < 0) z = {-z.im, z.re};  // times i
    result.push_back({z.re, z.im});
    if (z.im == 0) result.push_back({0, z.re});
  }
  return result;
}
