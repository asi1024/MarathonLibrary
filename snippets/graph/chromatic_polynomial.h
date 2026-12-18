#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <vector>

#include <atcoder/modint>


// The chromatic polynomial p[0] + p[1] x + ... + p[n] x^n, mod MOD (a prime below 2^30), of a
// loopless graph on n <= 20 vertices, adj[v] being the bitmask of the neighbours of v, in
// O(2^n n^2) time and 90 MB for n = 20.
//
// It counts the partitions into k independent sets for every k, taking off one at a time the set
// of the largest vertex left. After k steps, dp[X] for X a subset of [0, m), m = n - k, counts the
// ways to have covered exactly X and [m, n). A step is a subset convolution for each j, the
// largest vertex left, with the independent sets within [0, j) - adj[j].
template <uint32_t MOD = 998244353>
std::vector<atcoder::static_modint<MOD>> ChromaticPolynomial(const std::vector<uint32_t>& adj) {
  static_assert(MOD < (1u << 30));
  using mint = atcoder::static_modint<MOD>;
  const int n = adj.size();
  if (n == 0) return {1};
  // ind[s][t]: the independent subsets of size t of s, a subset of [0, n - 1).
  std::vector<std::array<uint32_t, 20>> ind(1 << (n - 1)), f(1 << (n - 1));
  ind[0][0] = 1;
  for (uint32_t s = 1; s < ind.size(); s++) {
    const uint32_t a = s & (s - 1), b = a & ~adj[std::countr_zero(s)];
    ind[s][0] = 1;
    for (int t = 1; t < n; t++) ind[s][t] = ind[a][t] + ind[b][t - 1];
  }
  // The ranked zeta transform of f over [0, size), or its inverse.
  auto transform = [&](uint32_t size, bool inverse) {
    for (uint32_t w = 1; w < size; w *= 2) {
      for (uint32_t x0 = 0; x0 < size; x0 += 2 * w) {
        for (uint32_t x = x0 + w; x < x0 + 2 * w; x++) {
          for (int r = 0; r < n; r++) {
            const uint32_t y = f[x][r] + (inverse ? MOD - f[x - w][r] : f[x - w][r]);
            f[x][r] = std::min(y, y - MOD);
          }
        }
      }
    }
  };
  std::vector<mint> classes(n + 1);  // the partitions into k independent sets
  std::vector<uint32_t> dp(1 << n, 0), next;
  dp[0] = 1;
  for (int m = n; m > 0; m--) {
    next.assign(1 << (m - 1), 0);
    for (int j = 0; j < m; j++) {
      // X and [j + 1, m) are covered, X a subset of [0, j). The set of j adds an independent B
      // within [0, j) - X - adj[j], to give next[X | B] in this block of next.
      const uint32_t size = 1 << j, mask = ~adj[j];
      const uint32_t* from = dp.data() + (1 << m) - (2 << j);
      uint32_t* to = next.data() + (1 << (m - 1)) - size;
      for (uint32_t x = 0; x < size; x++) {
        f[x].fill(0);
        f[x][std::popcount(x)] = from[x];
      }
      transform(size, false);
      for (uint32_t x = 0; x < size; x++) {
        const auto& c = ind[x & mask];
        const int s = std::popcount(x);
        for (int d = j; d >= s; d--) {  // ranks below |x| are not read in the end
          uint64_t sum = 0;  // below 20 * 2^30 * C(19, 9)
          for (int r = d - s; r <= s; r++) sum += uint64_t(f[x][r]) * c[d - r];
          f[x][d] = sum % MOD;
        }
      }
      transform(size, true);
      for (uint32_t x = 0; x < size; x++) {
        const uint32_t y = to[x] + f[x][std::popcount(x)];
        to[x] = std::min(y, y - MOD);
      }
    }
    classes[n - m + 1] = next.back();
    dp.swap(next);
  }
  // p(x) is the sum of classes[k] x (x - 1) ... (x - k + 1).
  std::vector<mint> p(n + 1), falling(n + 1);
  falling[0] = 1;
  for (int k = 1; k <= n; k++) {
    for (int i = k; i > 0; i--) falling[i] = falling[i - 1] - falling[i] * (k - 1);
    falling[0] *= -(k - 1);
    for (int i = 0; i <= k; i++) p[i] += classes[k] * falling[i];
  }
  return p;
}
