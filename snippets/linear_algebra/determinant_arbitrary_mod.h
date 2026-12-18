#pragma once

#include <cstdint>
#include <utility>
#include <vector>


// Determinant mod m (any m below 2^30, not necessarily prime) of a square matrix of any uint64
// entries, -x given as m - x, by elimination without division in O(N^3 + N^2 log m). Each row is
// cleared against the pivot row by one row operation when the pivot divides its entry, and
// otherwise by Euclid's algorithm on the two entries, whose steps are composed into one 2 x 2
// operation of determinant +-1 on the two rows; the pivot shrinks to a proper divisor each time, so
// this happens at most log2 m times a column. As in Determinant, entries are reduced only every 16
// columns and the inner loop runs over blocks of 8.
inline uint32_t DeterminantArbitraryMod(std::vector<std::vector<uint64_t>> a, uint32_t m) {
  const int n = a.size(), w = (n + 7) / 8 * 8;
  for (auto& row : a) row.resize(w);
  std::vector<uint32_t> pivot(w);
  uint64_t det = 1 % m;
  bool negative = false;
  for (int c = 0; c < n; c++) {
    if (c % 16 == 0) {
      for (int r = c; r < n; r++) {
        for (int j = c; j < n; j++) a[r][j] %= m;
      }
    }
    int p = c;
    while (p < n && a[p][c] % m == 0) p++;
    if (p == n) return 0;
    if (p != c) {
      std::swap(a[p], a[c]);
      negative = !negative;
    }
    for (int j = c; j < n; j++) pivot[j] = a[c][j] % m;
    for (int r = c + 1; r < n; r++) {
      uint64_t* row = a[r].data();
      const uint64_t x = row[c] % m;
      if (x == 0) continue;
      if (x % pivot[c] == 0) {
        const uint32_t f = m - x / pivot[c];
        // The entries left of column c are no longer read, so a block may start there.
        for (int j = c / 8 * 8; j < w; j += 8) {
          for (int k = 0; k < 8; k++) row[j + k] += uint64_t(f) * pivot[j + k];
        }
        continue;
      }
      // (pivot row, row) <- t (pivot row, row), with (u, v) the entries in column c.
      uint64_t u = pivot[c], v = x, t00 = 1, t01 = 0, t10 = 0, t11 = 1;
      while (v > 0) {
        const uint64_t q = u / v;
        u -= q * v;
        std::swap(u, v);
        t00 = (t00 + (m - q) * t10) % m;
        t01 = (t01 + (m - q) * t11) % m;
        std::swap(t00, t10);
        std::swap(t01, t11);
        negative = !negative;
      }
      for (int j = c; j < n; j++) {
        const uint64_t y = row[j] % m;
        row[j] = (t10 * pivot[j] + t11 * y) % m;
        pivot[j] = (t00 * pivot[j] + t01 * y) % m;
      }
    }
    det = det * pivot[c] % m;
  }
  return negative && det ? m - det : det;
}
