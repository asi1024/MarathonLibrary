#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/modint>


// Brings a (N x M, any uint64 entries, -x given as MOD - x) to reduced row echelon form mod MOD (a
// prime below 2^30) in place in O(N M rank): the pivot rows on top, each pivot 1, every entry
// reduced. Returns the pivot columns and d, the product of the pivots and of the signs of the row
// swaps, by which the row operations divide determinants: d = det a when a is square and
// invertible. As in Determinant, an entry grows by less than MOD^2 a pivot, so it is reduced only
// every 16 pivots, and the rows are updated in blocks of 8.
template <uint32_t MOD = 998244353>
std::pair<std::vector<int>, uint32_t> GaussJordan(std::vector<std::vector<uint64_t>>& a) {
  static_assert(MOD < (1u << 30) && atcoder::internal::is_prime<MOD>);
  using mint = atcoder::static_modint<MOD>;
  const int n = a.size(), m = n ? a[0].size() : 0, w = (m + 7) / 8 * 8;
  for (auto& row : a) row.resize(w);
  std::vector<uint32_t> pivot(w);
  std::vector<int> cols;
  mint d = 1;
  for (int c = 0; c < m && int(cols.size()) < n; c++) {
    const int k = cols.size();
    int p = k;
    while (p < n && a[p][c] % MOD == 0) p++;
    if (p == n) continue;
    if (k % 16 == 0) {
      for (auto& row : a) {
        for (int j = c; j < m; j++) row[j] %= MOD;
      }
    }
    if (p != k) {
      std::swap(a[p], a[k]);
      d = -d;
    }
    d *= a[k][c];
    const uint64_t inv = mint(a[k][c]).inv().val();
    // The pivot row is zero left of c, so a block may start there.
    for (int j = c / 8 * 8; j < w; j++) a[k][j] = pivot[j] = a[k][j] % MOD * inv % MOD;
    for (int i = 0; i < n; i++) {
      uint64_t* row = a[i].data();
      if (i == k || row[c] % MOD == 0) continue;
      const uint32_t f = MOD - row[c] % MOD;
      for (int j = c / 8 * 8; j < w; j += 8) {
        for (int t = 0; t < 8; t++) row[j + t] += uint64_t(f) * pivot[j + t];
      }
    }
    cols.push_back(c);
  }
  for (auto& row : a) {
    row.resize(m);
    for (auto& x : row) x %= MOD;
  }
  return {cols, d.val()};
}

// The rank of a (any uint64 entries, -x given as MOD - x) mod MOD in O(N M rank).
template <uint32_t MOD = 998244353>
int MatrixRank(std::vector<std::vector<uint64_t>> a) {
  return GaussJordan<MOD>(a).first.size();
}

// The inverse mod MOD of a square matrix (N >= 1), or an empty matrix if it is singular, in
// O(N^3): [a | I] is brought to [I | a^-1].
template <uint32_t MOD = 998244353>
std::vector<std::vector<uint64_t>> MatrixInverse(std::vector<std::vector<uint64_t>> a) {
  const int n = a.size();
  for (int i = 0; i < n; i++) {
    a[i].resize(2 * n);
    a[i][n + i] = 1;
  }
  if (GaussJordan<MOD>(a).first[n - 1] != n - 1) return {};
  for (auto& row : a) row.erase(row.begin(), row.begin() + n);
  return a;
}

// The solutions of a x = b mod MOD, for a N x M with N >= 1, in O(N M min(N, M)): one solution x,
// then a basis of the kernel of a; none if there is no solution.
template <uint32_t MOD = 998244353>
std::vector<std::vector<uint64_t>> LinearEquation(std::vector<std::vector<uint64_t>> a,
                                                  const std::vector<uint64_t>& b) {
  const int n = a.size(), m = a[0].size();
  for (int i = 0; i < n; i++) a[i].push_back(b[i]);
  const std::vector<int> cols = GaussJordan<MOD>(a).first;
  if (!cols.empty() && cols.back() == m) return {};
  std::vector<std::vector<uint64_t>> x(1, std::vector<uint64_t>(m));
  for (int k = 0; k < int(cols.size()); k++) x[0][cols[k]] = a[k][m];
  // A free column c gives the kernel vector e_c minus the column c of the pivot rows above it.
  for (int c = 0, k = 0; c < m; c++) {
    if (k < int(cols.size()) && cols[k] == c) {
      k++;
      continue;
    }
    auto& v = x.emplace_back(m);
    v[c] = 1;
    for (int i = 0; i < k; i++) v[cols[i]] = (MOD - a[i][c]) % MOD;
  }
  return x;
}

// The adjugate adj a = det a a^-1 mod MOD of a square matrix (N >= 1) in O(N^3). [a | I] is
// brought to [R | T] with T a = R, so adj a = adj R adj T^-1 = d adj R T. R = I if a is invertible.
// If rank a = N - 1, the last row of R is zero and its free column is q (from 0), so the last
// column of adj R is (-1)^(q + N - 1) u, for the kernel vector u of R with u_q = 1, and the others
// are zero: adj a = (-1)^(q + N - 1) d u v^T, v^T the last row of T. Otherwise adj a = 0.
template <uint32_t MOD = 998244353>
std::vector<std::vector<uint64_t>> Adjugate(std::vector<std::vector<uint64_t>> a) {
  const int n = a.size();
  for (int i = 0; i < n; i++) {
    a[i].resize(2 * n);
    a[i][n + i] = 1;
  }
  const auto [cols, d] = GaussJordan<MOD>(a);
  std::vector<std::vector<uint64_t>> adj(n, std::vector<uint64_t>(n));
  if (cols[n - 1] == n - 1) {
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) adj[i][j] = a[i][n + j] * d % MOD;
    }
  } else if (n == 1 || cols[n - 2] < n) {
    int q = 0;
    while (q < n - 1 && cols[q] == q) q++;
    std::vector<uint64_t> u(n);
    u[q] = (n - 1 - q) % 2 ? MOD - d : d;  // with the factor (-1)^(q + N - 1) d
    for (int k = 0; k < q; k++) u[k] = (MOD - a[k][q]) * u[q] % MOD;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) adj[i][j] = u[i] * a[n - 1][n + j] % MOD;
    }
  }
  return adj;
}
