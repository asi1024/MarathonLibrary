#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// exp f mod x^n, for f[0] = 0 and mint an NTT-friendly static_modint such as modint998244353 (not
// 10^9 + 7) with mod < 2^30, online from k g[k] = the sum of i f[i] g[k - i]: 65 ms for n = 5e5.
// A block of m terms is cut into b = 16 of s; once sub-block j is solved, its part of each later
// one j' is a cyclic product of length 2s with the transform of i f[i] over [(j' - j - 1) s,
// (j' - j + 1) s), shared by the blocks of size m. The parts of j' are summed in 64 bits before
// its one inverse transform.
template <class mint>
std::vector<mint> FpsExp(const std::vector<mint>& f, int n) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  constexpr int B = 16;  // sums of up to B - 1 products below 2^60 fit in 64 bits
  static_assert(mint::mod() < (1 << 30));
  const uint64_t mod = mint::mod();
  const int len = std::max<int>(B, std::bit_ceil(unsigned(n)));
  std::vector<mint> d(len), g(len), inv(len + 1);  // g[k]: k g[k] so far, until solved
  for (int i = 1; i < std::min<int>(f.size(), len); i++) d[i] = f[i] * i;
  inv[1] = 1;
  for (int i = 2; i <= len; i++) inv[i] = -inv[mod % i] * (mod / i);
  std::vector<std::vector<std::vector<mint>>> dt(32);  // dt[log2 s][t]: the transforms of d
  auto solve = [&](this auto&& self, int l, int m) -> void {
    if (m <= B) {
      for (int k = std::max(l, 1); k < l + m; k++) {
        uint64_t sum = g[k].val();
        for (int i = l; i < k; i++) sum += uint64_t(d[k - i].val()) * g[i].val();
        g[k] = sum % mod * inv[k];
      }
      return;
    }
    const int b = std::min(B, m / B), s = m / b;
    const mint c = mint(2 * s).inv();
    auto& ds = dt[std::countr_zero(unsigned(s))];
    std::vector<std::vector<mint>> gt(b);
    std::vector<uint64_t> sum(2 * s);
    std::vector<mint> a(2 * s);
    for (int j = 0; j < b && l + j * s < n; j++) {
      if (j > 0) {
        for (int t = std::max<int>(ds.size(), 1); t <= j; t++) {
          ds.resize(t + 1);
          ds[t].assign(d.begin() + (t - 1) * s, d.begin() + (t + 1) * s);
          atcoder::internal::butterfly(ds[t]);
        }
        std::fill(sum.begin(), sum.end(), 0);
        for (int i = 0; i < j; i++) {
          for (int x = 0; x < 2 * s; x++) sum[x] += uint64_t(gt[i][x].val()) * ds[j - i][x].val();
        }
        for (int x = 0; x < 2 * s; x++) a[x] = mint::raw(sum[x] % mod);
        atcoder::internal::butterfly_inv(a);  // times 2s, x^(2s+i) wrapped onto x^i for i < s
        for (int x = 0; x < s; x++) g[l + j * s + x] += a[s + x] * c;
      }
      self(l + j * s, s);
      if (j + 1 < b) {
        gt[j].assign(2 * s, mint(0));
        std::copy(g.begin() + l + j * s, g.begin() + l + (j + 1) * s, gt[j].begin());
        atcoder::internal::butterfly(gt[j]);
      }
    }
  };
  g[0] = 1;
  solve(0, len);
  g.resize(n);
  return g;
}
