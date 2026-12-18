#pragma once

#include <algorithm>
#include <bit>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>

#include "snippets/polynomial/fps_inv.h"


// log f mod x^n, for f[0] = 1 and mint an NTT-friendly static_modint such as modint998244353 (not
// 10^9 + 7), in the time of 13 butterflies of length L = bit_ceil(n - 1): 65 ms for n = 5e5. It is
// the integral of q = f' / f mod x^(n-1): from h = 1 / f mod x^(L/2), q = q0 + x^(L/2) q1 with
// q0 = f' h mod x^(L/2) and q1 = (f' - f q0) / x^(L/2) h mod x^(L/2), cyclic products of length L,
// the two with h sharing its transform.
template <class mint>
std::vector<mint> FpsLog(const std::vector<mint>& f, int n) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  std::vector<mint> g(n);
  if (n <= 1) return g;
  const int size = f.size(), s = n - 1, len = std::max(2u, std::bit_ceil(unsigned(s)));
  const int k = len / 2;
  auto df = [&](int i) { return i + 1 < size ? f[i + 1] * (i + 1) : mint(0); };
  std::vector<mint> q(len), h = FpsInv(f, k), a(len), b(len);
  for (int i = 0; i < k; i++) q[i] = df(i);
  h.resize(len);
  atcoder::internal::butterfly(q);
  atcoder::internal::butterfly(h);
  for (int i = 0; i < len; i++) q[i] *= h[i];
  atcoder::internal::butterfly_inv(q);  // f' h, times len
  const mint c = mint(len).inv();
  for (int i = 0; i < k; i++) a[i] = q[i] *= c;
  atcoder::internal::butterfly(a);
  std::copy(f.begin(), f.begin() + std::min(size, len), b.begin());
  atcoder::internal::butterfly(b);
  for (int i = 0; i < len; i++) b[i] *= a[i];
  atcoder::internal::butterfly_inv(b);  // f q0, times len, wrapped only below x^k
  for (int i = 0; i < k; i++) a[i] = k + i < s ? df(k + i) - b[k + i] * c : mint(0);
  std::fill(a.begin() + k, a.end(), mint(0));
  atcoder::internal::butterfly(a);
  for (int i = 0; i < len; i++) a[i] *= h[i];
  atcoder::internal::butterfly_inv(a);  // q1, times len
  for (int i = 0; k + i < s; i++) q[k + i] = a[i] * c;
  g[1] = 1;
  for (int i = 2; i < n; i++) g[i] = -g[mint::mod() % i] * (mint::mod() / i);
  for (int i = 1; i < n; i++) g[i] *= q[i - 1];
  return g;
}
