#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>

#include "snippets/polynomial/fps_inv.h"


// f, the transform of length n by butterfly of a polynomial of degree < n, becomes its transform
// of length 2n, for twist[i] = z^i / n and z^2 the root of unity of order n that butterfly takes:
// in bit-reversed order the new points are z times the old ones.
template <class mint>
void DoubleTransform(std::vector<mint>& f, const std::vector<mint>& twist) {
  std::vector<mint> g(f);
  atcoder::internal::butterfly_inv(g);
  for (size_t i = 0; i < g.size(); i++) g[i] *= twist[i];
  atcoder::internal::butterfly(g);
  f.insert(f.end(), g.begin(), g.end());
}

// [x^k] p / q for q[0] != 0 and mint an NTT-friendly static_modint such as modint998244353 (not
// 10^9 + 7), in 4 butterflies of length n = bit_ceil(max(|p|, |q|)) per halving of k down to n,
// then FpsInv of length k < n: 200 ms for |q| = 1e5 + 1 and k = 1e18. By Bostan and Mori,
// p(x) / q(x) = p(x) q(-x) / v(x^2) for v(x^2) = q(x) q(-x), and k keeps the even or the odd part
// of the numerator. p and q are kept as transforms of length 2n, in which -x swaps the two points
// of each pair (w, -w): the parts and v come at the n points w^2, and DoubleTransform takes them
// back to 2n.
template <class mint>
mint BostanMori(std::vector<mint> p, std::vector<mint> q, uint64_t k) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int n = std::bit_ceil(std::max(p.size(), q.size()));
  const mint g = atcoder::internal::primitive_root<mint::mod()>;
  const mint z = g.pow((mint::mod() - 1) / (2 * n));
  // 1 / w for the pair at 2i, 2i + 1, w = z^bitrev(i) for bitrev over log2(n) bits.
  std::vector<mint> twist(n), inv_w(n);
  twist[0] = mint(n).inv(), inv_w[0] = 1;
  for (int i = 1; i < n; i++) twist[i] = twist[i - 1] * z;
  for (int b = 1; b < n; b *= 2) {
    const mint s = z.pow(2 * n - n / (2 * b));
    for (int i = 0; i < b; i++) inv_w[b + i] = inv_w[i] * s;
  }
  int steps = 0;  // each doubles p, the parts being left undivided by 2
  if (k >= uint64_t(n)) {
    p.resize(2 * n), q.resize(2 * n);
    atcoder::internal::butterfly(p);
    atcoder::internal::butterfly(q);
    while (true) {
      const bool odd = k & 1;
      for (int i = 0; i < n; i++) {
        const mint a = p[2 * i] * q[2 * i + 1], b = p[2 * i + 1] * q[2 * i];
        p[i] = odd ? (a - b) * inv_w[i] : a + b;
        q[i] = q[2 * i] * q[2 * i + 1];
      }
      p.resize(n), q.resize(n);
      k >>= 1, steps++;
      if (k < uint64_t(n)) break;
      DoubleTransform(p, twist), DoubleTransform(q, twist);
    }
    atcoder::internal::butterfly_inv(p);  // both times n
    atcoder::internal::butterfly_inv(q);
  }
  q = FpsInv(q, k + 1);
  mint s = 0;
  for (int j = 0; j <= int(k) && j < int(p.size()); j++) s += p[j] * q[k - j];
  return s * mint(2).inv().pow(steps);
}

// [x^k], ..., [x^(k + m - 1)] of p / q for q[0] != 0, m >= 1 and mint an NTT-friendly static_modint
// such as modint998244353 (not 10^9 + 7), d = max(|q| - 1, |p|): 5 butterflies of length
// n = bit_ceil(d + 1) per halving of k down to d, then FpsInv of length d + m - 1 and 3 calls to
// atcoder::convolution: 280 ms for d = 1e5, k = 1e18 and m = 1 (370 ms for m = 5e5); 8n bytes a
// halving. The coefficients a_i satisfy q_0 a_(i+d) + ... + q_d a_i = 0, so
// a_(k+i) = r_0 a_i + ... + r_(d-1) a_(i+d-1) for r = x^k mod x^d q(1/x), whose reversal is
// q b mod x^d, b = [x^(k-d+1)], ..., [x^k] of 1 / q. b, at l = k - d + 1, is [x^(d-t)], ... of
// q(-x) c(x^2) for c the d terms of 1 / v at (l - d + t) / 2, t = (l - d) mod 2 and
// v(x^2) = q(x) q(-x), down to l < d and FpsInv. On the way down the transforms of length 2n of q
// are kept, and c(x^2) at the pair (w, -w) is c at w^2: a product with swapped pairs.
template <class mint>
std::vector<mint> BostanMoriRange(const std::vector<mint>& p, std::vector<mint> q, uint64_t k,
                                  int m) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int d = std::max<int>({int(q.size()) - 1, int(p.size()), 1});
  q.resize(d + 1);
  if (k < uint64_t(d)) {
    std::vector<mint> a = atcoder::convolution(p, FpsInv(q, k + m));
    a.resize(k + m);
    return std::vector<mint>(a.begin() + k, a.end());
  }
  const int n = std::bit_ceil(unsigned(d + 1));
  const mint g = atcoder::internal::primitive_root<mint::mod()>;
  const mint z = g.pow((mint::mod() - 1) / (2 * n)), inv_2n = mint(2 * n).inv();
  std::vector<mint> twist(n);
  twist[0] = mint(n).inv();
  for (int i = 1; i < n; i++) twist[i] = twist[i - 1] * z;
  std::vector<std::vector<mint>> fs;  // the transforms of q, level by level
  std::vector<int> ts;
  std::vector<mint> f(q);
  f.resize(2 * n);
  atcoder::internal::butterfly(f);
  uint64_t l = k + 1 - d;
  while (l >= uint64_t(d)) {
    std::vector<mint> v(n);
    for (int i = 0; i < n; i++) v[i] = f[2 * i] * f[2 * i + 1];
    DoubleTransform(v, twist);
    ts.push_back((l - d) & 1);
    l = (l - d + 1) / 2;
    fs.push_back(std::move(f));
    f = std::move(v);
  }
  atcoder::internal::butterfly_inv(f);
  f.resize(d + 1);
  for (mint& x : f) x *= inv_2n;
  std::vector<mint> b = FpsInv(f, l + d);
  b.erase(b.begin(), b.begin() + l);
  for (; !fs.empty(); fs.pop_back(), ts.pop_back()) {
    std::vector<mint>& h = fs.back();
    for (mint& x : b) x *= inv_2n;
    b.resize(n);
    atcoder::internal::butterfly(b);
    for (int i = 0; i < n; i++) {
      const mint x = h[2 * i] * b[i];
      h[2 * i] = h[2 * i + 1] * b[i], h[2 * i + 1] = x;
    }
    atcoder::internal::butterfly_inv(h);
    b.assign(h.begin() + d - ts.back(), h.begin() + 2 * d - ts.back());
  }
  std::vector<mint> r = atcoder::convolution(q, b);
  r.resize(d);
  std::vector<mint> a = atcoder::convolution(atcoder::convolution(r, p), FpsInv(q, d + m - 1));
  a.resize(d - 1 + m);
  return std::vector<mint>(a.begin() + d - 1, a.end());
}

// a_k for the linear recurrence a_i = c_1 a_(i-1) + ... + c_d a_(i-d) (i >= d), given its first
// terms a, at least d, and q = {1, -c_1, ..., -c_d}: the sum of a_i x^i is p / q for p = a q mod
// x^d. If only terms are known, at least 2 d, q is BerlekampMassey(a), of berlekamp_massey.h. As
// for BostanMori, mint is NTT-friendly: 10^9 + 7, which BerlekampMassey takes, is not supported.
template <class mint>
mint LinearRecurrence(std::vector<mint> a, const std::vector<mint>& q, uint64_t k) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  a.resize(q.size() - 1);
  std::vector<mint> p = atcoder::convolution(a, q);
  p.resize(q.size() - 1);
  return BostanMori(p, q, k);
}

// a_k, ..., a_(k + m - 1) of the same, m >= 1.
template <class mint>
std::vector<mint> LinearRecurrenceRange(std::vector<mint> a, const std::vector<mint>& q, uint64_t k,
                                        int m) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  a.resize(q.size() - 1);
  std::vector<mint> p = atcoder::convolution(a, q);
  p.resize(q.size() - 1);
  return BostanMoriRange(p, q, k, m);
}
