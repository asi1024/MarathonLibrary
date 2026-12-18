#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/modint>


// Pfaffian mod MOD (a prime below 2^30) of a skew-symmetric matrix of even size n,
// a[j][i] = -a[i][j] mod MOD, of any uint64 entries, -x given as MOD - x, in O(n^3), of which only
// the upper triangle is read. For a pivot a[k][k + 1] = p != 0, found by swapping k + 1 with a
// later index in the rows and the columns, which negates the Pfaffian, row
// r += (a[k + 1][r] row k - a[k][r] row k + 1) / p for r > k + 1 clears a[r][k] and a[r][k + 1],
// and Pf = p Pf(rest), the rest still skew-symmetric: so only its upper triangle is updated, in
// half the time. Entries are reduced every 8 pivots, as in Determinant: 9 ms for n = 600.
template <uint32_t MOD = 998244353>
uint32_t Pfaffian(std::vector<std::vector<uint64_t>> a) {
  static_assert(MOD < (1u << 30) && atcoder::internal::is_prime<MOD>);
  using mint = atcoder::static_modint<MOD>;
  const int n = a.size(), m = (n + 7) / 8 * 8;
  for (auto& row : a) row.resize(m);
  std::vector<uint32_t> p0(m), p1(m);
  mint pf = 1;
  for (int k = 0; k < n; k += 2) {
    if (k % 16 == 0) {
      for (int r = k; r < n; r++) {
        for (int j = r; j < n; j++) a[r][j] %= MOD;
      }
    }
    const int s = k + 1;
    int p = s;
    while (p < n && a[k][p] % MOD == 0) p++;
    if (p == n) return 0;
    if (p != s) {
      // In the upper triangle: a[k][s] and a[k][p] trade places, as do a[s][j] and a[p][j] for
      // j > p; a[s][i] and a[i][p] for s < i < p trade places negated, and a[s][p] is negated.
      std::swap(a[k][s], a[k][p]);
      for (int i = s + 1; i < p; i++) {
        const uint64_t x = a[s][i] % MOD;
        a[s][i] = MOD - a[i][p] % MOD;
        a[i][p] = MOD - x;
      }
      a[s][p] = MOD - a[s][p] % MOD;
      for (int j = p + 1; j < n; j++) std::swap(a[s][j], a[p][j]);
      pf = -pf;
    }
    for (int j = k; j < n; j++) p0[j] = a[k][j] % MOD, p1[j] = a[s][j] % MOD;
    pf *= p0[s];
    const uint64_t inv = mint(p0[s]).inv().val();
    for (int r = k + 2; r < n; r++) {
      const uint32_t f0 = p1[r] * inv % MOD, f1 = MOD - p0[r] * inv % MOD;
      uint64_t* row = a[r].data();
      // The entries left of the diagonal are not read, so a block may start there.
      for (int j = r / 8 * 8; j < m; j += 8) {
        for (int t = 0; t < 8; t++) {
          row[j + t] += uint64_t(f0) * p0[j + t] + uint64_t(f1) * p1[j + t];
        }
      }
    }
  }
  return pf.val();
}
