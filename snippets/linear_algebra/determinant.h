#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/modint>


// Determinant mod MOD (a prime below 2^30; DeterminantArbitraryMod for others) of a square matrix
// of any uint64 entries, -x given as MOD - x, by Gaussian elimination in O(N^3) with one inverse
// per column. A row operation adds less than MOD^2 to an entry, so the entries are reduced only
// every 16 columns; the inner loop runs over blocks of 8.
//
// Example: the number of spanning trees of a graph of n vertices, by the matrix-tree theorem: the
// determinant of its Laplacian without row and column 0.
//
//   std::vector a(n, std::vector<uint64_t>(n));
//   for (auto [u, v] : edges) a[u][u]++, a[v][v]++, a[u][v] += MOD - 1, a[v][u] += MOD - 1;
//   a.erase(a.begin());
//   for (auto& row : a) row.erase(row.begin());
//   uint32_t trees = Determinant<MOD>(a);

template <uint32_t MOD = 998244353>
uint32_t Determinant(std::vector<std::vector<uint64_t>> a) {
  static_assert(MOD < (1u << 30) && atcoder::internal::is_prime<MOD>);
  using mint = atcoder::static_modint<MOD>;
  const int n = a.size(), m = (n + 7) / 8 * 8;
  for (auto& row : a) row.resize(m);
  std::vector<uint32_t> pivot(m);
  mint det = 1;
  for (int c = 0; c < n; c++) {
    if (c % 16 == 0) {
      for (int r = c; r < n; r++) {
        for (int j = c; j < n; j++) a[r][j] %= MOD;
      }
    }
    int p = c;
    while (p < n && a[p][c] % MOD == 0) p++;
    if (p == n) return 0;
    if (p != c) {
      std::swap(a[p], a[c]);
      det = -det;
    }
    for (int j = c; j < n; j++) pivot[j] = a[c][j] % MOD;
    det *= pivot[c];
    const uint64_t inv = mint(pivot[c]).inv().val();
    for (int r = c + 1; r < n; r++) {
      uint64_t* row = a[r].data();
      if (row[c] % MOD == 0) continue;
      const uint32_t f = MOD - row[c] % MOD * inv % MOD;
      // The entries left of column c are no longer read, so a block may start there.
      for (int j = c / 8 * 8; j < m; j += 8) {
        for (int k = 0; k < 8; k++) row[j + k] += uint64_t(f) * pivot[j + k];
      }
    }
  }
  return det.val();
}
