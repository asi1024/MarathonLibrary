#pragma once

#include <algorithm>
#include <utility>
#include <vector>

#include <atcoder/convolution>

#include "snippets/polynomial/fps_inv.h"


// The g of degree <= n = |f| with g(x) = f(0) + f(1) + ... + f(x - 1), for f nonempty and mint an
// NTT-friendly static_modint such as modint998244353 (not 10^9 + 7) with n < its mod, in FpsInv of
// length n and 3 butterflies of length bit_ceil(2n - 1). By Faulhaber's formula, m! g_m is the sum
// over j of (m - 1 + j)! f_(m - 1 + j) B_j / j!, B_j / j! = [x^j] x / (e^x - 1): a convolution with
// f reversed.
template <class mint>
std::vector<mint> PolynomialPrefixSum(std::vector<mint> f) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int n = f.size();
  std::vector<mint> fact(n + 1), ifact(n + 1), e(n), g(n + 1);
  fact[0] = 1;
  for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
  ifact[n] = fact[n].inv();
  for (int i = n; i > 0; i--) ifact[i - 1] = ifact[i] * i;
  for (int j = 0; j < n; j++) e[j] = ifact[j + 1], f[j] *= fact[j];  // (e^x - 1) / x
  std::reverse(f.begin(), f.end());
  f = atcoder::convolution(std::move(f), FpsInv(e, n));
  for (int m = 1; m <= n; m++) g[m] = f[n - m] * ifact[m];
  return g;
}
