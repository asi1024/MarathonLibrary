#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>


// An n x m matrix over F_2. Row i is the w = ceil(m / 64) words from a[i w], column j bit j % 64
// of word j / 64; the bits from m on are zero.
class F2Matrix {
public:
  int n, m, w;
  std::vector<uint64_t> a;

  F2Matrix(int n, int m) : n(n), m(m), w((m + 63) / 64), a(size_t(n) * w) {}

  uint64_t* operator[](int i) { return a.data() + size_t(i) * w; }
  const uint64_t* operator[](int i) const { return a.data() + size_t(i) * w; }
  bool Get(int i, int j) const { return (*this)[i][j / 64] >> j % 64 & 1; }
  void Flip(int i, int j) { (*this)[i][j / 64] ^= uint64_t(1) << j % 64; }
  void SwapRows(int i, int j) { std::swap_ranges((*this)[i], (*this)[i] + w, (*this)[j]); }

  // Sets row i to the characters '0' and '1' of s, then zeros if s is shorter than m. One
  // multiplication gathers the low bits of 8 bytes into the top byte, with no carries.
  void SetRow(int i, std::string_view s) {
    uint64_t* row = (*this)[i];
    std::fill_n(row, w, 0);
    const int len = std::min<int>(m, s.size());
    int j = 0;
    for (; j + 8 <= len; j += 8) {
      uint64_t x;
      std::memcpy(&x, s.data() + j, 8);
      row[j / 64] |= ((x & 0x0101010101010101) * 0x0102040810204080 >> 56) << j % 64;
    }
    for (; j < len; j++) row[j / 64] |= uint64_t(s[j] & 1) << j % 64;
  }

  // Row i as m characters '0' and '1', 8 at a time: three shifts spread 8 bits over 8 bytes.
  std::string RowString(int i) const {
    std::string s((m + 7) / 8 * 8, '0');
    for (int j = 0; j < m; j += 8) {
      uint64_t x = (*this)[i][j / 64] >> j % 64 & 255;
      x = (x | x << 28) & 0x0000000F0000000F;
      x = (x | x << 14) & 0x0003000300030003;
      x = (x | x << 7) & 0x0101010101010101;
      x |= 0x3030303030303030;
      std::memcpy(s.data() + j, &x, 8);
    }
    s.resize(m);
    return s;
  }

  // x ^= the sum of the rows y[0], ..., y[count - 1] on len words, in vectors of 4 words.
  static void Add(uint64_t* x, const uint64_t* const* y, int count, int len) {
    using V = uint64_t __attribute__((vector_size(32)));
    int l = 0;
    for (; l + 4 <= len; l += 4) {
      V v, u;
      std::memcpy(&v, x + l, sizeof(v));
      for (int t = 0; t < count; t++) {
        std::memcpy(&u, y[t] + l, sizeof(u));
        v ^= u;
      }
      std::memcpy(x + l, &v, sizeof(v));
    }
    for (; l < len; l++) {
      for (int t = 0; t < count; t++) x[l] ^= y[t][l];
    }
  }
  static void Add(uint64_t* x, const uint64_t* y, int len) { Add(x, &y, 1, len); }

  // The Method of the Four Russians. Sets table to the sums of the k <= 64 rows r, ..., r + k - 1
  // on the words [q, w), 8 rows to a table: entry x of table t, at (256 t + x) (w - q), is the sum
  // of the rows r + 8 t + j over the bits j of x.
  void Tables(std::vector<uint64_t>& table, int r, int k, int q) const {
    const int len = w - q;
    table.resize(size_t(len) * (256 * (k / 8) + (k % 8 ? 1 << k % 8 : 0)));
    for (int t = 0; 8 * t < k; t++) {
      uint64_t* entry = &table[size_t(256) * t * len];
      std::fill_n(entry, len, 0);
      for (int x = 1; x < 1 << std::min(8, k - 8 * t); x++) {
        std::copy_n(entry + size_t(x & (x - 1)) * len, len, entry + size_t(x) * len);
        Add(entry + size_t(x) * len, (*this)[r + 8 * t + std::countr_zero(unsigned(x))] + q, len);
      }
    }
  }

  // row ^= the sum of the rows that the bits of s select, from the tables of Tables(table, r, k, q)
  // on len = w - q words: one entry for every 8 rows.
  static void AddRows(uint64_t* row, const std::vector<uint64_t>& table, uint64_t s, int k,
                      int len) {
    const uint64_t* entry[8];
    for (int t = 0; 8 * t < k; t++) entry[t] = &table[size_t(len) * (256 * t + (s >> 8 * t & 255))];
    Add(row, entry, (k + 7) / 8, len);
  }

  // Gaussian elimination on the columns [0, cols), 64 at a time by the Method of the Four Russians:
  // the pivots of the 64 columns of word q are found and reduced among themselves, then each other
  // row adds those its word q selects, 8 at a time from tables. Rows [0, r) end up with the pivot
  // columns p_0 < ... < p_{r-1}, which are returned, and the rows from r zero on [0, cols); if
  // reduced, the pivot columns are zero above the pivots too. O((n + 512) w cols / 8) word
  // operations: for n = cols = 4096, 11 ms (35 ms reduced with w = 128, for the inverse).
  std::vector<int> Eliminate(int cols, bool reduced) {
    std::vector<int> pivots;
    std::vector<uint64_t> table;
    for (int c = 0; c < cols && int(pivots.size()) < n; c += 64) {
      const int r = pivots.size(), q = c / 64, len = w - q, width = std::min(64, cols - c);
      const uint64_t mask = width < 64 ? (uint64_t(1) << width) - 1 : ~uint64_t(0);
      auto bits = [&](int i) { return (*this)[i][q] & mask; };
      // Rows r, ..., r + k - 1 become the pivots, in the columns c + col[j], each zero in the
      // others: row i is one if the pivots found do not clear its bits.
      int k = 0, col[64];
      for (int i = r; i < n && k < width; i++) {
        uint64_t x = bits(i);
        for (int j = 0; j < k; j++) x ^= x >> col[j] & 1 ? bits(r + j) : 0;
        if (x == 0) continue;
        const uint64_t y = bits(i);
        for (int j = 0; j < k; j++) {
          if (y >> col[j] & 1) Add((*this)[i] + q, (*this)[r + j] + q, len);
        }
        col[k] = std::countr_zero(x);
        for (int j = 0; j < k; j++) {
          if (bits(r + j) >> col[k] & 1) Add((*this)[r + j] + q, (*this)[i] + q, len);
        }
        SwapRows(i, r + k++);
      }
      if (k == 0) continue;
      for (int j = 1; j < k; j++) {
        for (int l = j; l > 0 && col[l - 1] > col[l]; l--) {
          std::swap(col[l - 1], col[l]);
          SwapRows(r + l - 1, r + l);
        }
      }
      // index[b][x]: the pivots that the bits x of byte b select, as bits of a k-bit number.
      uint64_t index[8][256] = {};
      for (int j = 0; j < k; j++) {
        pivots.push_back(c + col[j]);
        index[col[j] / 8][1 << col[j] % 8] = uint64_t(1) << j;
      }
      for (int b = 0; b < 8; b++) {
        for (int x = 1; x < 256; x++) index[b][x] = index[b][x & (x - 1)] | index[b][x & -x];
      }
      Tables(table, r, k, q);
      const int bytes = col[k - 1] / 8 + 1;
      auto update = [&](int begin, int end) {
        for (int i = begin; i < end; i++) {
          uint64_t s = 0;
          for (int b = 0; b < bytes; b++) s |= index[b][bits(i) >> 8 * b & 255];
          if (s) AddRows((*this)[i] + q, table, s, k, len);
        }
      };
      if (reduced) update(0, r);
      update(r + k, n);
    }
    return pivots;
  }

  // The rank; a square matrix has determinant 1 if and only if its rank is n.
  int Rank() const { return F2Matrix(*this).Eliminate(m, false).size(); }

  // The inverse of a square matrix, if any, by Gauss-Jordan elimination on [a | I].
  std::optional<F2Matrix> Inverse() const {
    F2Matrix b(n, 64 * w + n), inverse(n, n);
    for (int i = 0; i < n; i++) {
      std::copy_n((*this)[i], w, b[i]);
      b.Flip(i, 64 * w + i);
    }
    if (int(b.Eliminate(n, true).size()) < n) return std::nullopt;
    for (int i = 0; i < n; i++) std::copy_n(b[i] + w, w, inverse[i]);
    return inverse;
  }

  // The solutions of A x = b, for the augmented matrix [A | b] that this is, with m - 1 unknowns: a
  // solution in row 0, then a basis of the kernel of A; no rows if there is none. By Gauss-Jordan
  // elimination: a free column f gives the solution of A x = 0 with x_f = 1 and 0 at the other
  // free columns.
  F2Matrix LinearEquation() const {
    const int u = m - 1;
    F2Matrix e = *this;
    const std::vector<int> pivots = e.Eliminate(u, true);
    const int r = pivots.size();
    for (int i = r; i < n; i++) {
      if (e.Get(i, u)) return F2Matrix(0, u);
    }
    F2Matrix x(1 + u - r, u);
    std::vector<int> id(u, 1);  // the row of x of each free column, 0 for the pivot columns
    for (int p : pivots) id[p] = 0;
    for (int f = 0, t = 1; f < u; f++) {
      if (id[f]) x.Flip(id[f] = t++, f);
    }
    for (int i = 0; i < r; i++) {
      if (e.Get(i, u)) x.Flip(0, pivots[i]);
      for (int f = pivots[i] + 1; f < u; f++) {
        if (id[f] && e.Get(i, f)) x.Flip(id[f], pivots[i]);
      }
    }
    return x;
  }
};

// The product a b, by the Method of the Four Russians: for every 64 rows of b, tables of the sums
// of each 8 of them, from which every row of the product adds the 8 sums that its word of a
// selects. O(n m k / 512 + m k / 2) word operations: 19 ms for n = m = k = 4096.
inline F2Matrix operator*(const F2Matrix& a, const F2Matrix& b) {
  F2Matrix c(a.n, b.m);
  std::vector<uint64_t> table;
  for (int q = 0; q < a.w; q++) {
    const int k = std::min(64, b.n - 64 * q);
    b.Tables(table, 64 * q, k, 0);
    for (int i = 0; i < a.n; i++) F2Matrix::AddRows(c[i], table, a[i][q], k, c.w);
  }
  return c;
}
