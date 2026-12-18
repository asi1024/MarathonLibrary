#pragma once

#include <algorithm>
#include <bit>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>

#include "snippets/polynomial/fps_inv.h"


// g with f g = 1 mod (x^n, y^m), for f[0] != 0, f and g holding the coefficient of x^i y^j at
// i m + j (MultivariateConvolution's layout for the sizes {m, n}), and mint an NTT-friendly
// static_modint such as modint998244353 (not 10^9 + 7), in twice the time of FpsInv for n m terms:
// 95 ms for n m = 5e5. Newton's iteration as in FpsInv, on rows of polynomials in y mod y^m, from k
// to k2 <= 2k rows, k2 being n halved some times and rounded up so that the lengths halve too. The
// products are univariate in t = y, x = t^(2m - 1), cyclic of length (k2 - 1)(2m - 1) + m or more,
// which wraps only below row k.
template <class mint>
std::vector<mint> FpsInv2D(std::vector<mint> f, int n, int m) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  f.resize(n * m);
  std::vector<mint> g = FpsInv(std::vector<mint>(f.begin(), f.begin() + m), m);
  g.resize(n * m);
  const int s = 2 * m - 1;
  for (int d = std::bit_width(unsigned(n - 1)) - 1; d >= 0; d--) {
    const int k = ((n - 1) >> (d + 1)) + 1, k2 = ((n - 1) >> d) + 1;
    const int len = std::bit_ceil(unsigned((k2 - 1) * s + m));
    std::vector<mint> a(len), b(len);
    for (int i = 0; i < k2; i++) std::copy_n(f.begin() + i * m, m, a.begin() + i * s);
    for (int i = 0; i < k; i++) std::copy_n(g.begin() + i * m, m, b.begin() + i * s);
    atcoder::internal::butterfly(a);
    atcoder::internal::butterfly(b);
    for (int i = 0; i < len; i++) a[i] *= b[i];
    atcoder::internal::butterfly_inv(a);  // f g, times len
    // Only rows k to k2 - 1, mod y^m, are kept: the gaps between them are cleared.
    int gap = 0;
    for (int i = k; i < k2; i++) {
      std::fill(a.begin() + gap, a.begin() + i * s, mint(0));
      gap = i * s + m;
    }
    std::fill(a.begin() + gap, a.end(), mint(0));
    atcoder::internal::butterfly(a);
    for (int i = 0; i < len; i++) a[i] *= b[i];
    atcoder::internal::butterfly_inv(a);  // x^k h g, times len^2
    const mint c = -mint(len).inv().pow(2);
    for (int i = k; i < k2; i++) {
      for (int j = 0; j < m; j++) g[i * m + j] = a[i * s + j] * c;
    }
  }
  return g;
}
