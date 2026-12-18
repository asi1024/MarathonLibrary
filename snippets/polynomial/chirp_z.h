#pragma once

#include <algorithm>
#include <bit>
#include <utility>
#include <vector>

#include <atcoder/convolution>


// f(a r^i) for i < m, the evaluation on a geometric sequence, for f nonempty, m >= 1 and mint an
// NTT-friendly static_modint such as modint998244353 (not 10^9 + 7), in 3 butterflies of length
// bit_ceil(|f| + m - 1). As i j = C(i + j, 2) - C(i, 2) - C(j, 2), r^C(i, 2) f(a r^i) is the sum of
// f_j a^j r^-C(j, 2) r^C(i + j, 2): a middle product, which a cyclic convolution of length
// |f| + m - 1 does not wrap onto.
template <class mint>
std::vector<mint> ChirpZ(const std::vector<mint>& f, mint a, mint r, int m) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int n = f.size(), l = n + m - 1, len = std::bit_ceil(unsigned(l));
  std::vector<mint> res(m);
  if (r == 0) {  // f(a), then f(0)
    for (int j = n - 1; j >= 0; j--) res[0] = res[0] * a + f[j];
    std::fill(res.begin() + 1, res.end(), f[0]);
    return res;
  }
  const mint ir = r.inv();
  std::vector<mint> x(len), y(len);
  mint p = 1, q = a;
  for (int j = 0; j < n; j++) x[n - 1 - j] = f[j] * p, p *= q, q *= ir;  // a^j r^-C(j, 2)
  p = 1, q = 1;
  for (int k = 0; k < l; k++) y[k] = p, p *= q, q *= r;  // r^C(k, 2)
  atcoder::internal::butterfly(x);
  atcoder::internal::butterfly(y);
  for (int i = 0; i < len; i++) x[i] *= y[i];
  atcoder::internal::butterfly_inv(x);
  p = mint(len).inv(), q = 1;
  for (int i = 0; i < m; i++) res[i] = x[n - 1 + i] * p, p *= q, q *= ir;  // r^-C(i, 2) / len
  return res;
}

// The f of degree < n with f(a r^i) = y_i for i < n, the a r^i distinct, for mint an NTT-friendly
// static_modint such as modint998244353 (not 10^9 + 7), in 6 butterflies of length
// bit_ceil(2n - 1). Take a = 1, f(a x) having the values y_i at r^i. By Lagrange, the reversal of f
// is prod_j (1 - r^j x) times sum_i z_i / (1 - r^i x) mod x^n,
// z_i = y_i / prod_{j != i} (r^i - r^j); the sum is that of Z(r^k) x^k with Z = sum_i z_i x^i, a
// chirp-z transform, and by the q-binomial theorem the product is that of
// (-1)^k r^C(k, 2) [n choose k]_r x^k. With Q_k = (1 - r) ... (1 - r^k),
// prod_{j != i} (r^i - r^j) = (-1)^i r^(C(i, 2) + i (n - 1 - i)) Q_i Q_(n - 1 - i).
template <class mint>
std::vector<mint> InverseChirpZ(const std::vector<mint>& y, mint a, mint r) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int n = y.size();
  if (n <= 2) {  // the only sizes for a = 0 or r = 0
    if (n < 2) return y;
    const mint c = (y[1] - y[0]) / (a * r - a);
    return {y[0] - c * a, c};
  }
  std::vector<mint> pw(n + 1), iq(n), z(n), p(n), f(n);  // r^k, 1 / Q_k
  pw[0] = 1;
  for (int k = 1; k <= n; k++) pw[k] = pw[k - 1] * r;
  mint q = 1;
  for (int k = 1; k < n; k++) q *= 1 - pw[k];
  iq[n - 1] = q.inv();
  for (int k = n - 1; k > 0; k--) iq[k - 1] = iq[k] * (1 - pw[k]);
  // (-1)^i r^-(C(i, 2) + i (n - 1 - i)) = (-1)^i r^C(i + 1, 2) s^i, s = r^-(n - 1)
  const mint s = pw[n - 1].inv();
  q = 1;
  for (int i = 0; i < n; i++) z[i] = y[i] * q * iq[i] * iq[n - 1 - i], q *= -pw[i + 1] * s;
  // [n choose k]_r = (1 - r^n) ... (1 - r^(n - k + 1)) / Q_k, zero for 0 < k < n if r^n = 1
  mint num = 1;
  q = 1;
  for (int k = 0; k < n; k++) p[k] = num * q * iq[k], num *= 1 - pw[n - k], q *= -pw[k];
  const std::vector<mint> u = atcoder::convolution(std::move(p), ChirpZ(z, mint(1), r, n));
  const mint ia = a.inv();
  q = 1;
  for (int i = 0; i < n; i++) f[i] = u[n - 1 - i] * q, q *= ia;
  return f;
}
