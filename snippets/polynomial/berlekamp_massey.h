#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>


// The shortest linear recurrence of s by Berlekamp-Massey in O(|s| L), over a static_modint of a
// prime MOD < 2^30: C with C[0] = 1 and the least L = |C| - 1 such that the sum of C[j] s[i - j]
// over j <= L is 0 for L <= i < |s|, so that s(x) C(x) mod x^|s| has degree below L; it is unique
// if |s| >= 2 L. When the sum d at i is not 0, C -= d / d' x^(i - i') B, B being C as it was
// before the last change of L, at i' with sum d'. The sums are taken 16 products at a time and
// the update vectorises with Shoup's multiplication: 12 ms for |s| = 10^4 and L = 5000.
template <class mint>
std::vector<mint> BerlekampMassey(const std::vector<mint>& s) {
  constexpr uint32_t MOD = mint::mod();
  static_assert(MOD < (1u << 30));
  const int n = s.size();
  // rs = s reversed, so the sum at i reads rs[n - 1 - i + j] for j <= L; padded for the blocks.
  std::vector<uint32_t> rs(n + 16), c(n + 17), b(n + 17), b_shoup(n + 17), old;
  for (int i = 0; i < n; i++) rs[n - 1 - i] = s[i].val();
  c[0] = b[0] = 1;
  b_shoup[0] = (uint64_t(1) << 32) / MOD;
  int l = 0, lb = 0, shift = 1;
  mint inv_db = 1;
  for (int i = 0; i < n; i++, shift++) {
    const uint32_t* y = rs.data() + n - 1 - i;
    uint64_t sum = 0;
    for (int j = 0; j <= l; j += 16) {
      uint64_t t = 0;
      for (int k = 0; k < 16; k++) t += uint64_t(c[j + k]) * y[j + k];
      sum += t % MOD;
    }
    const mint d = sum;
    if (d == 0) continue;
    if (2 * l <= i) old.assign(c.begin(), c.begin() + l + 1);
    // c[shift + j] += g b[j] for g = -d / d', g b[j] mod MOD being g b[j] - floor(g b_shoup[j] /
    // 2^32) MOD in [0, 2 MOD) for b_shoup[j] = floor(b[j] 2^32 / MOD).
    const uint32_t g = MOD - (d * inv_db).val();
    uint32_t* z = c.data() + shift;
#pragma GCC ivdep
    for (int j = 0; j <= lb; j++) {
      const uint32_t q = uint64_t(g) * b_shoup[j] >> 32;
      const uint32_t x = z[j] + g * b[j] - q * MOD, x2 = std::min(x, x - 2 * MOD);
      z[j] = std::min(x2, x2 - MOD);
    }
    if (2 * l <= i) {
      std::copy(old.begin(), old.end(), b.begin());
      for (int j = 0; j <= l; j++) b_shoup[j] = (uint64_t(b[j]) << 32) / MOD;
      lb = l, l = i + 1 - l, shift = 0, inv_db = d.inv();
    }
  }
  std::vector<mint> res(l + 1);
  for (int j = 0; j <= l; j++) res[j] = mint::raw(c[j]);
  return res;
}
