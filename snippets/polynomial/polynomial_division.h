#pragma once

#include <algorithm>
#include <utility>
#include <vector>

#include <atcoder/convolution>

#include "snippets/polynomial/fps_inv.h"


// f = q g + r with deg r < deg g, for g with a nonzero leading coefficient g.back(), and mint an
// NTT-friendly static_modint such as modint998244353 (not 10^9 + 7), in O(n log n): q has
// |f| - |g| + 1 coefficients (none if |f| < |g|) and r has |g| - 1, the high ones possibly zero.
// The reversed q is rev(f) / rev(g) mod x^|q|; r = f - q g needs only the low |g| - 1 terms of
// both.
template <class mint>
std::pair<std::vector<mint>, std::vector<mint>> PolynomialDivMod(const std::vector<mint>& f,
                                                                 const std::vector<mint>& g) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int n = f.size(), m = g.size(), k = n - m + 1;
  std::vector<mint> r(f.begin(), f.begin() + std::min(n, m - 1));
  r.resize(m - 1);
  if (k <= 0) return {{}, r};
  const std::vector<mint> rf(f.rbegin(), f.rbegin() + k);
  const std::vector<mint> rg(g.rbegin(), g.rbegin() + std::min(m, k));
  std::vector<mint> q = atcoder::convolution(rf, FpsInv(rg, k));
  q.resize(k);
  std::reverse(q.begin(), q.end());
  if (m > 1) {
    const int l = std::min(k, m - 1);
    const auto gq = atcoder::convolution(std::vector<mint>(g.begin(), g.end() - 1),
                                         std::vector<mint>(q.begin(), q.begin() + l));
    for (int i = 0; i < m - 1; i++) r[i] -= gq[i];
  }
  return {q, r};
}
