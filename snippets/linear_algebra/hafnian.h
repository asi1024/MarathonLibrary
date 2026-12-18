#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/set_power_series/set_power_series_exp.h"


// Hafnian mod MOD (odd, below 2^30) of a symmetric matrix of even size n of any uint64 entries,
// -x given as MOD - x, the sum over the perfect matchings of the products of their entries, in
// O(n^2 2^(n/2)): 53 ms for n = 38. A perfect matching and the pairs {2i, 2i + 1} make up cycles
// that alternate between the two, each through a set S of pairs, so the hafnian is exp c at the
// full set for c[S] the sum over the cycles through S. Such a cycle is walked once from the lowest
// pair {x, x + 1} of S: x, x + 1, then an entry and a pair at a time, and back to x. walk[T][v]
// sums the walks through the pairs T above x that end at v after a pair, and the sums r[u] over v
// of walk[T][v] a[v][u] give walk[T + the pair of u][u ^ 1], and c[{x} + T] = r[x].
template <uint32_t MOD = 998244353>
uint32_t Hafnian(const std::vector<std::vector<uint64_t>>& a) {
  static_assert(MOD % 2 == 1 && MOD < (1u << 30));
  using mint = atcoder::static_modint<MOD>;
  const int k = a.size() / 2;
  if (k == 0) return 1;
  std::vector<mint> c(1 << k);
  // Each walk[T][v] read is written first, so one array serves all x.
  std::vector<uint32_t> walk(size_t(2 * k) << (k - 1));
  for (int p = 0; p < k; p++) {
    // The vertices 2 p + v for v < l, padded to w; the pair q above p is 2 q + 2, 2 q + 3.
    const int m = k - 1 - p, l = 2 * m + 2, w = (l + 7) / 8 * 8;
    std::vector<uint32_t> b(w * w);
    for (int v = 0; v < l; v++) {
      for (int u = 0; u < l; u++) b[v * w + u] = a[2 * p + v][2 * p + u] % MOD;
    }
    walk[0] = 0, walk[1] = 1;
    std::vector<uint64_t> r(w);
    for (uint32_t t = 0; t < (1u << m); t++) {
      const uint32_t* x = walk.data() + size_t(t) * l;
      std::fill(r.begin(), r.end(), 0);
      int pairs = 0;
      auto add = [&](int v) {  // the rows v and v + 1, two at a time for fewer loads of r
        const uint32_t *y0 = b.data() + v * w, *y1 = y0 + w;
        for (int u = 0; u < w; u += 8) {
          for (int s = 0; s < 8; s++) {
            r[u + s] += uint64_t(x[v]) * y0[u + s] + uint64_t(x[v + 1]) * y1[u + s];
          }
        }
        if (++pairs % 8 == 0) {
          for (auto& z : r) z %= MOD;
        }
      };
      if (t == 0) add(0);
      for (uint32_t s = t; s != 0; s &= s - 1) add(2 * std::countr_zero(s) + 2);
      c[t << (p + 1) | 1u << p] = r[0] % MOD;
      for (uint32_t s = ~t & ((1u << m) - 1); s != 0; s &= s - 1) {
        const int q = std::countr_zero(s);
        uint32_t* y = walk.data() + size_t(t | 1u << q) * l;
        y[2 * q + 2] = r[2 * q + 3] % MOD;
        y[2 * q + 3] = r[2 * q + 2] % MOD;
      }
    }
  }
  // At the full set, exp c is the sum over the S with the top pair of c[S] (exp c)[the rest].
  const int h = 1 << (k - 1);
  const auto e = SetPowerSeriesExp(std::vector<mint>(c.begin(), c.begin() + h));
  mint haf = 0;
  for (int t = 0; t < h; t++) haf += e[t] * c[2 * h - 1 - t];
  return haf.val();
}
