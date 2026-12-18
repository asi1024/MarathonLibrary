#pragma once

#include <bit>
#include <vector>

#include <atcoder/convolution>


// f(c), f(c + 1), ..., f(c + m - 1) from f(0), ..., f(n - 1), for f of degree < n, n, m >= 1 and
// mint an NTT-friendly static_modint such as modint998244353 (not 10^9 + 7) with n + m <= its mod,
// in 3 butterflies of length bit_ceil(n + m - 1). By Lagrange, f(x) = P(x) sum_j g_j / (x - j) for
// x not in [0, n), with P(x) = x (x - 1) ... (x - n + 1) and
// g_j = (-1)^(n - 1 - j) f(j) / (j! (n - 1 - j)!). Over x - j = s_t = c - n + 1 + t, t < n + m - 1,
// the sum is a middle product, which a cyclic convolution of length n + m - 1 does not wrap onto,
// and P(c + i) is s_i ... s_(i + n - 1).
template <class mint>
std::vector<mint> ShiftOfSamplingPoints(const std::vector<mint>& f, mint c, int m) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int n = f.size(), l = n + m - 1, len = std::bit_ceil(unsigned(l));
  std::vector<mint> s(l), h(len), g(len), ifact(n), res(m);
  // An s_t = 0 is set to 1: it only meets the x in [0, n), whose f(x) is known.
  mint p = 1, v = c - (n - 1);
  for (int t = 0; t < l; t++, v++) s[t] = v == 0 ? 1 : v, h[t] = p, p *= s[t];
  p = p.inv();
  for (int t = l - 1; t >= 0; t--) h[t] *= p, p *= s[t];  // 1 / s_t
  p = mint(len).inv();
  for (int t = 0; t < n; t++) p *= s[t];
  for (int i = 0; i < m; i++) {
    res[i] = p;  // P(c + i) / len
    if (i + 1 < m) p *= s[i + n] * h[i];
  }
  p = 1;
  for (int i = 1; i < n; i++) p *= i;
  ifact[n - 1] = p.inv();
  for (int i = n - 1; i > 0; i--) ifact[i - 1] = ifact[i] * i;
  for (int j = 0; j < n; j++) {
    g[j] = f[j] * ifact[j] * ifact[n - 1 - j];
    if ((n - 1 - j) % 2) g[j] = -g[j];
  }
  atcoder::internal::butterfly(g);
  atcoder::internal::butterfly(h);
  for (int i = 0; i < len; i++) g[i] *= h[i];
  atcoder::internal::butterfly_inv(g);
  for (int i = 0; i < m; i++) {
    const unsigned x = (c + i).val();
    res[i] = x < unsigned(n) ? f[x] : g[n - 1 + i] * res[i];
  }
  return res;
}
