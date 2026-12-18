#pragma once

#include <bit>
#include <cstdint>
#include <utility>
#include <vector>


// For D = d + 1 below the mod of mint, a static_modint: s[i] = r^0 0^d + ... + r^(i-1) (i-1)^d
// for i <= D and ifact[i] = 1 / i!, and returns c = the sum of r^i i^d over all i >= 0 for r != 1,
// 0 for r = 1, in O(D) time and 8 bytes a term. i^d comes from a linear sieve, a product at each
// composite and a power at each prime, 16 at a time: at a prime i, the j < 2i that no smaller
// number has marked are primes. s_i = c + r^i f(i) for a polynomial f of degree < D, whose D-th
// difference is 0: c (1 - r)^D is the sum of C(D, i) (-r)^(D-i) s_i. The products that run along
// i alternate between two chains, which pipeline.
template <class mint>
mint ExpPolySums(mint r, int d, std::vector<mint>& s, std::vector<mint>& ifact) {
  const int D = d + 1;
  s.assign(D + 1, 0);
  s[0] = d == 0, s[1] = 1;
  std::vector<std::pair<int, mint>> primes;  // p, p^d
  const mint r2 = r * r;
  mint sum = 0, rp0 = 1, rp1 = r, f0 = 1, f1 = 1;
  for (int i = 0; i <= D; i++) {
    if (i >= 2 && s[i] == 0) {  // a prime with no power yet
      int k = 0;
      mint b[16], e[16];
      for (int j = i; j < 2 * i && j <= D && k < 16; j++) {
        if (s[j] == 0) b[k] = j, e[k++] = 1;
      }
      for (int bit = std::bit_width(unsigned(d)) - 1; bit >= 0; bit--) {
        for (int t = 0; t < k; t++) e[t] *= e[t];
        if (d >> bit & 1) {
          for (int t = 0; t < k; t++) e[t] *= b[t];
        }
      }
      for (int t = 0; t < k; t++) s[b[t].val()] = e[t], primes.push_back({b[t].val(), e[t]});
    }
    for (auto [p, pd] : primes) {
      if (int64_t(i) * p > D) break;
      s[i * p] = s[i] * pd;
      if (i % p == 0) break;
    }
    const mint t = s[i] * rp0;  // i^d becomes s_i: it is no longer needed
    s[i] = sum, sum += t, rp0 *= r2;
    std::swap(rp0, rp1);
    if (i > 0) f0 *= i, std::swap(f0, f1);
  }
  const mint fact = f0 * f1;
  ifact.resize(D + 1);
  ifact[D] = fact.inv(), ifact[D - 1] = ifact[D] * D;
  for (int i = D - 1; i > 0; i--) ifact[i - 1] = ifact[i + 1] * mint(uint64_t(i) * (i + 1));
  if (r == 1) return 0;
  mint a = 0, w0 = 1, w1 = -r;  // (-r)^(D - i)
  for (int i = D; i >= 0; i--) {
    a += ifact[i] * ifact[D - i] * w0 * s[i], w0 *= r2;
    std::swap(w0, w1);
  }
  return a * fact / (1 - r).pow(D);
}

// The sum of r^i i^d over all i >= 0, 0^0 = 1, for r != 1 (the limit for a rational |r| < 1),
// d >= 0 and mint a static_modint with d + 1 < its mod, in O(d): 105 ms for d = 1e7.
template <class mint>
mint SumOfExponentialTimesPolynomialLimit(mint r, int d) {
  std::vector<mint> s, ifact;
  return ExpPolySums(r, d, s, ifact);
}

// The sum of r^i i^d over 0 <= i < n, 0^0 = 1, for d >= 0 and mint a static_modint with d + 1 <
// its mod, in O(d): 170 ms for d = 1e7. For n > D = d + 1 it is c + r^(n-D) g(n), g(i) =
// (s_i - c) r^(D-i) of degree < D (D for r = 1, c being 0), by Lagrange from i = 0, ..., D: the
// sum of g(i) (-1)^(D-i) / (i! (D-i)!) times the products of n - j over j > i, run down into s,
// and over j < i, run up.
template <class mint>
mint SumOfExponentialTimesPolynomial(mint r, int d, uint64_t n) {
  std::vector<mint> s, ifact;
  const mint c = ExpPolySums(r, d, s, ifact);
  const int D = d + 1;
  if (n <= uint64_t(D)) return s[n];
  const mint x = n;
  mint w = 1, v = r * (D - x), p0 = 1, p1 = 1, sum = 0;  // w: the product of r j - r x, j > i
  for (int i = D; i >= 0; i--) s[i] = (s[i] - c) * ifact[i] * ifact[D - i] * w, w *= v, v -= r;
  for (int i = 0; i <= D; i++) sum += s[i] * p0 * p1, p0 *= x - i, std::swap(p0, p1);
  return c + r.pow(n - D) * sum;
}
