#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>

#include "snippets/number_theory/sqrt_mod.h"


// Some g with g^2 = f mod x^n, or an empty vector if there is none, for mint an NTT-friendly
// static_modint such as modint998244353 (not 10^9 + 7), in the time of 11 butterflies of length
// bit_ceil(n): 50 ms for n = 5e5. f = c x^d (1 + ...) has one iff d is even and c a square, or
// f = 0 mod x^n. Newton's iteration doubles the terms m of g, alongside h = 1 / g mod x^(m/2) and
// its transform at length m: g += (f - g^2) h / 2, where the cyclic square of g of length m is
// g^2 = f mod x^m plus its high terms wrapped.
template <class mint>
std::vector<mint> FpsSqrt(const std::vector<mint>& f, int n) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int size = std::min<int>(f.size(), n);
  int d = 0;
  while (d < size && f[d] == 0) d++;
  if (d == size) return std::vector<mint>(n);
  if (d % 2 == 1) return {};
  const int64_t s = SqrtMod(f[d].val(), mint::mod());
  if (s < 0) return {};
  const int len = n - d / 2;
  std::vector<mint> a(std::bit_ceil(unsigned(len)));  // f / x^d
  std::copy(f.begin() + d, f.begin() + std::min<int>(f.size(), d + a.size()), a.begin());
  std::vector<mint> g{s}, h{g[0].inv()}, hf{h};
  for (int m = 1; m < len; m *= 2) {
    std::vector<mint> gf(g), e(2 * m);
    atcoder::internal::butterfly(gf);
    if (m > 1) {  // h = h - h (g h - 1) mod x^m, with g h - 1 = O(x^(m/2))
      std::vector<mint> t(m);
      for (int i = 0; i < m; i++) t[i] = gf[i] * hf[i];
      atcoder::internal::butterfly_inv(t);  // g h, times m, wrapped only below x^(m/2)
      std::fill_n(t.begin(), m / 2, mint(0));
      atcoder::internal::butterfly(t);
      for (int i = 0; i < m; i++) t[i] *= hf[i];
      atcoder::internal::butterfly_inv(t);  // h (g h - 1), times m^2
      const mint c = -mint(m).inv().pow(2);
      h.resize(m);
      for (int i = m / 2; i < m; i++) h[i] = t[i] * c;
    }
    for (int i = 0; i < m; i++) gf[i] *= gf[i];
    atcoder::internal::butterfly_inv(gf);  // g^2, times m, x^(m+i) wrapped onto x^i
    const mint im = mint(m).inv();
    for (int i = 0; i < m; i++) e[i] = a[i] + a[m + i] - gf[i] * im;  // (f - g^2) / x^m
    atcoder::internal::butterfly(e);
    hf.assign(2 * m, mint(0));
    std::copy(h.begin(), h.end(), hf.begin());
    atcoder::internal::butterfly(hf);
    for (int i = 0; i < 2 * m; i++) e[i] *= hf[i];
    atcoder::internal::butterfly_inv(e);  // (f - g^2) h / x^m, times 2m
    const mint c = mint(4 * m).inv();
    g.resize(2 * m);
    for (int i = 0; i < m; i++) g[m + i] = e[i] * c;
  }
  std::vector<mint> res(n);
  std::copy_n(g.begin(), len, res.begin() + d / 2);
  return res;
}
