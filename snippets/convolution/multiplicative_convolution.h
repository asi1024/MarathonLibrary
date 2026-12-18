#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// c[k] = sum of a[i] b[j] over i j = k mod p, for a and b of size p, a prime, in O(p log p); mint
// is an NTT-friendly static_modint such as modint998244353 (not 10^9 + 7). Indices i = g^x (g a
// primitive root) multiply by adding x, a cyclic convolution of length p - 1.
template <class mint>
std::vector<mint> MulModPConvolution(const std::vector<mint>& a, const std::vector<mint>& b) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int p = a.size();
  const uint64_t g = atcoder::internal::primitive_root_constexpr(p);
  std::vector<mint> x(p - 1), y(p - 1), c(p);
  for (uint64_t i = 0, u = 1; i < x.size(); i++, u = u * g % p) x[i] = a[u], y[i] = b[u];
  auto z = atcoder::convolution(x, y);
  z.resize(2 * (p - 1));
  for (uint64_t i = 0, u = 1; i < x.size(); i++, u = u * g % p) c[u] = z[i] + z[i + p - 1];
  mint sum_a = 0, sum_b = 0;
  for (int i = 1; i < p; i++) sum_a += a[i], sum_b += b[i];
  c[0] = a[0] * (b[0] + sum_b) + sum_a * b[0];
  return c;
}

// c[k] = sum of a[i] b[j] over i j = k mod 2^n, for a and b of size 2^n, in O(2^n n); mint is a
// static_modint with 2^(n-2) dividing its mod - 1.
//
// The odd u mod 2^m are +-5^x, a group {+-1} x Z/2^(m-2) whose DFT makes the product pointwise.
// An index 2^s u holds u mod 2^(n-s), and i j has valuation s + t and odd part u v mod 2^(n-s-t),
// a quotient of both groups; butterfly gives the DFT in bit-reversed order, so that of a quotient
// is a prefix. Each level s is thus transformed once, and level d sums the prefixes of s + t = d.
// For m = 1 the group of m = 2 is used, the odd part 1 taken as +1 and both +-1 read as 1.
template <class mint>
std::vector<mint> MulMod2nConvolution(const std::vector<mint>& a, const std::vector<mint>& b) {
  const int n = std::countr_zero(a.size());
  // f[s][e]: the DFT at level s, on the characters taking -1 to (-1)^e, in butterfly's order.
  auto transform = [n](const std::vector<mint>& v) {
    std::vector<std::array<std::vector<mint>, 2>> f(n);
    for (int s = 0; s < n; s++) {
      const uint32_t mask = (1u << (n - s)) - 1, size = (mask >> 2) + 1;
      auto& [f0, f1] = f[s];
      f0.resize(size), f1.resize(size);
      for (uint32_t x = 0, u = 1; x < size; x++, u = u * 5 & mask) {
        f0[x] = v[u << s];
        if (mask > 1) f1[x] = v[(-u & mask) << s];
      }
      atcoder::internal::butterfly(f0), atcoder::internal::butterfly(f1);
      for (uint32_t x = 0; x < size; x++) {
        const mint l = f0[x], r = f1[x];
        f0[x] = l + r, f1[x] = l - r;
      }
    }
    return f;
  };
  const auto fa = transform(a), fb = transform(b);
  std::vector<mint> c(a.size());
  mint rest = 0;  // the sum of c[k] over k != 0
  for (int d = 0; d < n; d++) {
    const uint32_t mask = (1u << (n - d)) - 1, size = (mask >> 2) + 1;
    std::vector<mint> g0(size), g1(size);
    for (int s = 0; s <= d; s++) {
      const auto& [a0, a1] = fa[s];
      const auto& [b0, b1] = fb[d - s];
      for (uint32_t x = 0; x < size; x++) g0[x] += a0[x] * b0[x], g1[x] += a1[x] * b1[x];
    }
    const mint inv = mint(2 * size).inv();
    for (uint32_t x = 0; x < size; x++) {
      const mint l = g0[x], r = g1[x];
      g0[x] = (l + r) * inv, g1[x] = (l - r) * inv;
    }
    atcoder::internal::butterfly_inv(g0), atcoder::internal::butterfly_inv(g1);
    for (uint32_t x = 0, u = 1; x < size; x++, u = u * 5 & mask) {
      c[u << d] += g0[x], c[(-u & mask) << d] += g1[x];
      rest += g0[x] + g1[x];
    }
  }
  mint sum_a = 0, sum_b = 0;
  for (uint32_t i = 0; i < a.size(); i++) sum_a += a[i], sum_b += b[i];
  c[0] = sum_a * sum_b - rest;
  return c;
}
