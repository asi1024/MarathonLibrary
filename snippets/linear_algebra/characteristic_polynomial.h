#pragma once

#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/modint>


// The characteristic polynomial det(x I - A) mod MOD (a prime below 2^30) of a square matrix of any
// uint64 entries, -x given as MOD - x, its n + 1 coefficients from x^0, in O(n^3): 19 ms for
// n = 500. A is brought to an upper Hessenberg H by similarity: for each column c, row
// r -= f_r row c + 1 clears a[r][c] for r > c + 1, and column c + 1 += the sum of f_r column r
// undoes it on the other side. Then p_(i + 1) = (x - h_ii) p_i - the sum over j < i of h_ji
// h_(j + 1, j) ... h_(i, i - 1) p_j. The entries of H are kept reduced, for the sums down its
// columns; the p_j are summed lazily.
template <uint32_t MOD = 998244353>
std::vector<uint32_t> CharacteristicPolynomial(const std::vector<std::vector<uint64_t>>& a) {
  static_assert(MOD < (1u << 30) && atcoder::internal::is_prime<MOD>);
  using mint = atcoder::static_modint<MOD>;
  const int n = a.size(), m = (n + 15) / 16 * 16;
  std::vector<std::vector<uint32_t>> h(n, std::vector<uint32_t>(m));
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) h[i][j] = a[i][j] % MOD;
  }
  std::vector<uint32_t> f(m), pivot(m), shoup(m);
  for (int c = 0; c + 2 < n; c++) {
    int p = c + 1;
    while (p < n && h[p][c] == 0) p++;
    if (p == n) continue;
    if (p != c + 1) {
      std::swap(h[p], h[c + 1]);
      for (auto& row : h) std::swap(row[p], row[c + 1]);
    }
    const uint64_t inv = mint(h[c + 1][c]).inv().val();
    for (int j = c; j < n; j++) {
      pivot[j] = h[c + 1][j];
      shoup[j] = (uint64_t(pivot[j]) << 32) / MOD;
    }
    std::fill(f.begin(), f.end(), 0);
    for (int r = c + 2; r < n; r++) f[r] = h[r][c] * inv % MOD;
    for (int i = 0; i < n; i++) {
      uint32_t* row = h[i].data();
      if (i > c + 1 && f[i] != 0) {
        // row += g pivot for g = -f[i] by Shoup's multiplication: g pivot[j] mod MOD is
        // g pivot[j] - floor(g shoup[j] / 2^32) MOD in [0, 2 MOD), a vector of 32-bit lanes.
        const uint32_t g = MOD - f[i];
#pragma GCC ivdep
        for (int j = c; j < n; j++) {
          const uint32_t q = uint64_t(g) * shoup[j] >> 32;
          const uint32_t x = row[j] + g * pivot[j] - q * MOD, y = std::min(x, x - 2 * MOD);
          row[j] = std::min(y, y - MOD);
        }
      }
      // row[c + 1] += the sum of f[r] row[r], 16 products at a time.
      uint64_t sum = row[c + 1];
      for (int j = (c + 2) / 16 * 16; j < m; j += 16) {
        uint64_t s = 0;
        for (int t = 0; t < 16; t++) s += uint64_t(f[j + t]) * row[j + t];
        sum += s % MOD;
      }
      row[c + 1] = sum % MOD;
    }
  }
  // p[i] has i + 1 coefficients, padded with zeros to a multiple of 8.
  std::vector<std::vector<uint32_t>> p(n + 1);
  p[0] = {1, 0, 0, 0, 0, 0, 0, 0};
  std::vector<uint32_t> t(n);
  std::vector<uint64_t> acc(n + 8);
  for (int i = 0; i < n; i++) {
    // t[j] = -h_ji h_(j + 1, j) ... h_(i, i - 1) for lo < j <= i, the rest being zero.
    int lo = i;
    for (uint64_t prod = 1; lo >= 0 && prod != 0; lo--) {
      t[lo] = MOD - prod * h[lo][i] % MOD;
      if (lo > 0) prod = prod * h[lo][lo - 1] % MOD;
    }
    std::fill(acc.begin(), acc.begin() + i + 1, 0);
    for (int j = i; j > lo; j--) {
      const uint32_t* q = p[j].data();
      for (int d = 0; d <= j; d += 8) {
        for (int k = 0; k < 8; k++) acc[d + k] += uint64_t(t[j]) * q[d + k];
      }
      if ((i - j) % 16 == 15) {
        for (int d = 0; d <= i; d++) acc[d] %= MOD;
      }
    }
    p[i + 1].resize((i + 9) / 8 * 8);
    for (int d = 0; d <= i; d++) p[i + 1][d] = (acc[d] + (d > 0 ? p[i][d - 1] : 0)) % MOD;
    p[i + 1][i + 1] = 1;
  }
  p[n].resize(n + 1);
  return p[n];
}
