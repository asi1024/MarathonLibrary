#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

#include "snippets/set_power_series/subset_convolution.h"


// log s, the t with t[0] = 0 and exp t = s, for s of size 2^n with s[0] = 1 (not read) over a
// static_modint with a prime MOD < 2^30, in O(2^n n^2): 70 ms for n = 20. At each S it is the
// log of the polynomial f of the ranked zeta transform, f[0] = 1, from d = x (log f)' = x f' / f:
// d[k] = k f[k] - the sum of d[i] f[k - i] over 0 < i < k, f being 0 past |S|. The chains on k
// of 8 blocks are interleaved, for the processor to overlap them.
template <class mint>
std::vector<mint> SetPowerSeriesLog(const std::vector<mint>& s) {
  using Z = RankedZeta<mint>;
  constexpr int B = Z::B;
  Z z(s);
  const int n = z.n, g = std::min(8, z.Blocks());
  const mint r32 = mint(1ull << 32);
  const uint32_t r64 = (r32 * r32).val();
  std::vector<uint32_t> inv(n + 1), d(g * (n + 1) * B);  // inv[k] = 2^32 / k
  for (int k = 1; k <= n; k++) inv[k] = (r32 / k).val();
  for (int i0 = 0; i0 < z.Blocks(); i0 += g) {
    for (int i = i0; i < i0 + g; i++) {
      uint32_t* f = z.Block(i);
      const int top = std::popcount(unsigned(i)) + Z::LOG_B;
      for (int j = B; j < (top + 1) * B; j++) f[j] = Z::Reduce(uint64_t(f[j]) * r64);  // f 2^32
    }
    for (int k = 1; k <= n; k++) {
      for (int i = i0; i < i0 + g; i++) {
        const int top = std::popcount(unsigned(i)) + Z::LOG_B;
        const uint32_t* f = z.Block(i);
        uint32_t* di = d.data() + (i - i0) * (n + 1) * B;
        Z::Dot(di + k * B, di, f, std::max(1, k - top), k - 1, k);
        for (int t = 0; t < B; t++) {
          const uint32_t y = Z::Reduce(uint64_t(f[k * B + t]) * k) - di[k * B + t];
          di[k * B + t] = std::min(y, y + Z::MOD);
        }
      }
    }
    for (int i = i0; i < i0 + g; i++) {
      uint32_t* f = z.Block(i);
      const uint32_t* di = d.data() + (i - i0) * (n + 1) * B;
      for (int k = std::popcount(unsigned(i)); k <= n; k++) {
        for (int t = 0; t < B; t++) f[k * B + t] = Z::Reduce(uint64_t(di[k * B + t]) * inv[k]);
      }
    }
  }
  return z.Mobius();
}
