#pragma once

#include <algorithm>
#include <bit>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>

#include "snippets/polynomial/fps_composition.h"
#include "snippets/polynomial/fps_exp.h"
#include "snippets/polynomial/fps_log.h"


// The sums over j of w[j] [x^j] g^i for i < n = |w|, for g[0] = 0 and mint an NTT-friendly
// static_modint such as modint998244353 (not 10^9 + 7): the transpose of FpsComposition, in its
// time. With L = bit_ceil(n), they are the coefficients of y^-1-i in [x^L-1] W(x) / (y - g(x)) in
// powers of 1/y, W the sum of w[j] x^(L-1-j). By Bostan and Mori, [x^2m-1] P(x, y) / Q_d(x, y) is
// [x^m-1] U / Q_d+1, x U(x^2) the odd part of P(x, y) Q_d(-x, y), down to P(0, y) / y^L. The odd
// part at the pair of points +-u is the difference of the products over 2u, 1 / u being the
// transform of t^(4L-1).
template <class mint>
std::vector<mint> FpsPowerProjection(const std::vector<mint>& g, const std::vector<mint>& w) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int n = w.size(), len = std::bit_ceil(unsigned(n));
  const auto transforms = FpsGraeffeTransforms(g, len);
  std::vector<mint> p(4 * len), inv_t(4 * len);
  for (int j = 0; j < n; j++) p[len - 1 - j] = w[j];
  inv_t[4 * len - 1] = 1;
  atcoder::internal::butterfly(inv_t);
  const mint c = mint(4 * len).inv();
  for (int m = len, d = 0; m > 1; m /= 2, d++) {  // p: P in rows of 2m, x^m and up zero
    const std::vector<mint>& q = transforms[d];
    atcoder::internal::butterfly(p);
    for (int i = 0; i < 2 * len; i++) {
      p[i] = (p[2 * i] * q[2 * i + 1] - p[2 * i + 1] * q[2 * i]) * inv_t[2 * i] * c;
    }
    p.resize(2 * len);
    atcoder::internal::butterfly_inv(p);
    for (int i = 0; i < 2 * len; i += m) std::fill_n(p.begin() + i + m / 2, m / 2, mint(0));
    p.resize(4 * len);
  }
  std::vector<mint> r(n);
  for (int i = 0; i < n; i++) r[i] = p[2 * (len - 1 - i)];
  return r;
}

// g with f(g(x)) = g(f(x)) = x mod x^n, for f[0] = 0 and f[1] != 0, and mint an NTT-friendly
// static_modint such as modint998244353 (not 10^9 + 7) with mod < 2^30 (for FpsExp), in the time of
// FpsPowerProjection: 290 ms for n = 2^17. By Lagrange, (n-1) [x^n-1] f^i is
// i [x^n-1-i] (x / g)^(n-1) for 0 < i < n, and g / x is exp(-log((x / g)^(n-1)) / (n-1)) once the
// constant term f[1]^(n-1) is divided out, over f[1].
template <class mint>
std::vector<mint> FpsCompositionalInverse(const std::vector<mint>& f, int n) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  if (n < 2) return std::vector<mint>(n);
  std::vector<mint> g(n), w(n), s(n - 1), inv(n);
  w[n - 1] = 1;
  const std::vector<mint> p = FpsPowerProjection(f, w);
  const mint c = f[1].inv(), e = c.pow(n - 1) * (n - 1);
  inv[1] = 1;
  for (int i = 2; i < n; i++) inv[i] = -inv[mint::mod() % i] * (mint::mod() / i);
  for (int i = 1; i < n; i++) s[n - 1 - i] = p[i] * inv[i] * e;
  s = FpsLog(s, n - 1);
  for (mint& x : s) x *= -inv[n - 1];
  s = FpsExp(s, n - 1);
  for (int i = 1; i < n; i++) g[i] = s[i - 1] * c;
  return g;
}
