#pragma once

#include <algorithm>
#include <utility>
#include <vector>

#include <atcoder/convolution>


// f(x + c), for f nonempty and mint an NTT-friendly static_modint such as modint998244353 (not
// 10^9 + 7) with |f| <= its mod, in 3 butterflies of length bit_ceil(2 |f| - 1): k! [x^k] f(x + c)
// is the sum of (k + j)! f_(k + j) c^j / j!, a convolution with f reversed.
template <class mint>
std::vector<mint> TaylorShift(std::vector<mint> f, mint c) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int n = f.size();
  std::vector<mint> fact(n), ifact(n), e(n);
  fact[0] = 1;
  for (int i = 1; i < n; i++) fact[i] = fact[i - 1] * i;
  ifact[n - 1] = fact[n - 1].inv();
  for (int i = n - 1; i > 0; i--) ifact[i - 1] = ifact[i] * i;
  mint p = 1;
  for (int j = 0; j < n; j++) e[j] = ifact[j] * p, p *= c, f[j] *= fact[j];
  std::reverse(f.begin(), f.end());
  f = atcoder::convolution(std::move(f), std::move(e));
  f.resize(n);
  std::reverse(f.begin(), f.end());
  for (int k = 0; k < n; k++) f[k] *= ifact[k];
  return f;
}
