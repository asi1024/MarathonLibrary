#pragma once

#include <algorithm>
#include <cstdint>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/berlekamp_massey.h"


// Determinant mod MOD (a prime below 2^30) of an n x n matrix A given by its K nonzero entries
// {row, column, value} of any uint64 values, -x given as MOD - x, by Wiedemann's algorithm in
// O(n (n + K)): 50 ms for n = 3000 and K = 10^4. For a random diagonal D, the minimal polynomial of
// B = A D is its characteristic polynomial with a chance of at least 1 - n^2 / (2 MOD) if A is
// nonsingular, and Berlekamp-Massey finds it from the u B^i v, i < 2 n, for random u and v with a
// chance of at least 1 - 2 n / MOD: det A is (-1)^n times its constant term, over det D. What is
// found always divides the minimal polynomial, so a zero constant term means det A = 0; a shorter
// one with a nonzero constant term is a failure, and all is tried again, 10 times at most before A
// is taken as singular.
template <uint32_t MOD = 998244353>
uint32_t SparseDeterminant(int n, const std::vector<std::tuple<int, int, uint64_t>>& entries) {
  static_assert(MOD < (1u << 30) && atcoder::internal::is_prime<MOD>);
  using mint = atcoder::static_modint<MOD>;
  const int k = entries.size();
  std::vector<int> start(n + 1), col(k);
  std::vector<uint32_t> val(k), b(k);
  for (const auto& [r, c, x] : entries) start[r + 1]++;
  for (int r = 0; r < n; r++) start[r + 1] += start[r];
  std::vector<int> pos(start.begin(), start.end() - 1);
  for (const auto& [r, c, x] : entries) col[pos[r]] = c, val[pos[r]++] = x % MOD;
  std::mt19937 rng(1);
  const int m = (n + 15) / 16 * 16;
  for (int attempt = 0; attempt < 10; attempt++) {
    std::vector<uint32_t> d(n), u(m), v(m), w(m);
    mint det_d = 1;
    for (int i = 0; i < n; i++) {
      d[i] = rng() % (MOD - 1) + 1, u[i] = rng() % MOD, v[i] = rng() % MOD;
      det_d *= d[i];
    }
    for (int j = 0; j < k; j++) b[j] = uint64_t(val[j]) * d[col[j]] % MOD;
    // s[i] = u v, then v = B v, for v = B^i v_0; sums of up to 16 products are reduced.
    std::vector<mint> s(2 * n);
    for (int i = 0; i < 2 * n; i++) {
      uint64_t dot = 0;
      for (int r = 0; r < m; r += 16) {
        uint64_t t = 0;
        for (int j = 0; j < 16; j++) t += uint64_t(u[r + j]) * v[r + j];
        dot += t % MOD;
      }
      s[i] = dot;
      for (int r = 0; r < n; r++) {
        uint64_t sum = 0;
        for (int j = start[r]; j < start[r + 1]; j += 16) {
          for (int e = std::min(j + 16, start[r + 1]), t = j; t < e; t++) {
            sum += uint64_t(b[t]) * v[col[t]];
          }
          sum %= MOD;
        }
        w[r] = sum;
      }
      std::swap(v, w);
    }
    const std::vector<mint> c = BerlekampMassey(s);
    if (c.back() == 0) return 0;
    if (int(c.size()) == n + 1) return ((n % 2 ? -c.back() : c.back()) / det_d).val();
  }
  return 0;
}
