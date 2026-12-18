#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/convolution>

#include "snippets/polynomial/fps_inv.h"
#include "snippets/polynomial/fps_pow.h"
#include "snippets/polynomial/taylor_shift.h"


// The Stirling numbers mod a prime, for mint an NTT-friendly static_modint such as modint998244353
// (not 10^9 + 7) with the sizes below its mod: s(n, k) are the signed ones of the first kind, the
// coefficients of x (x - 1) ... (x - n + 1) (the unsigned ones are (-1)^(n - k) s(n, k)), and
// S(n, k) those of the second kind, with x^n = the sum of S(n, k) x (x - 1) ... (x - k + 1).

// s(n, k) for k <= n, by doubling, f_2d(x) = f_d(x) f_d(x - d) with TaylorShift, in about 12
// butterflies of length bit_ceil(n): 60 ms for n = 5e5. A d of 2^i, whose 2d + 1 terms would double
// the transforms, gives way to 2^i - 1 and up to three more linear factors.
template <class mint>
std::vector<mint> StirlingFirstRow(int n) {
  if (n == 0) return {1};
  int d = n / 2;
  if (d > 1 && std::has_single_bit(unsigned(d))) d--;
  std::vector<mint> f = StirlingFirstRow<mint>(d), g = TaylorShift(f, -mint(d));
  f = atcoder::convolution(std::move(f), std::move(g));
  for (int i = 2 * d; i < n; i++) {  // times x - i
    f.push_back(0);
    for (int j = f.size() - 1; j > 0; j--) f[j] = f[j - 1] - f[j] * i;
    f[0] *= -i;
  }
  return f;
}

// s(i, k) for i < n, from (log(1 + x))^k / k!, their exponential generating function, by FpsPow
// of log(1 + x) / x: 130 ms for n = 5e5.
template <class mint>
std::vector<mint> StirlingFirstColumn(int k, int n) {
  std::vector<mint> res(n);
  if (k >= n) return res;
  const int m = n - k;
  const uint32_t mod = mint::mod();
  std::vector<mint> f(m), inv(m + 1);
  inv[1] = 1;
  for (int i = 2; i <= m; i++) inv[i] = -inv[mod % i] * (mod / i);
  for (int i = 0; i < m; i++) f[i] = i % 2 ? -inv[i + 1] : inv[i + 1];
  f = FpsPow(f, k, m);
  mint c = 1;  // i! / k!
  for (int i = k; i < n; i++) res[i] = f[i - k] * c, c *= i + 1;
  return res;
}

// S(n, k) for k <= n, the sum of (-1)^(k - i) i^n / (i! (k - i)!) over i, in one convolution: 35
// ms for n = 5e5. i^n is multiplicative, so only a prime i takes a pow.
template <class mint>
std::vector<mint> StirlingSecondRow(int n) {
  std::vector<mint> a(n + 1), b(n + 1);
  std::vector<int> lp(n + 1);  // the least prime factor of a composite
  a[0] = n == 0;
  if (n >= 1) a[1] = 1;
  for (int i = 2; i <= n; i++) {
    if (lp[i]) {
      a[i] = a[lp[i]] * a[i / lp[i]];
      continue;
    }
    a[i] = mint(i).pow(n);
    for (int64_t j = int64_t(i) * i; j <= n; j += i) {
      if (!lp[j]) lp[j] = i;
    }
  }
  mint c = 1;
  for (int i = 1; i <= n; i++) c *= i;
  c = c.inv();  // 1 / i!
  for (int i = n; i >= 0; i--) a[i] *= c, b[i] = i % 2 ? -c : c, c *= i;
  a = atcoder::convolution(std::move(a), std::move(b));
  a.resize(n + 1);
  return a;
}

// S(i, k) for i < n, from x^k / ((1 - x) (1 - 2x) ... (1 - kx)), their generating function,
// whose denominator is x (x - 1) ... (x - k) reversed, by StirlingFirstRow and FpsInv: 45 to 70
// ms for n = 5e5.
template <class mint>
std::vector<mint> StirlingSecondColumn(int k, int n) {
  std::vector<mint> res(n);
  if (k >= n) return res;
  std::vector<mint> f = StirlingFirstRow<mint>(k + 1);
  std::reverse(f.begin(), f.end());
  f = FpsInv(f, n - k);
  std::copy(f.begin(), f.end(), res.begin() + k);
  return res;
}
