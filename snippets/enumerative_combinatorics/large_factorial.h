#pragma once

#include <cstdint>
#include <vector>

#include "snippets/polynomial/shift_of_sampling_points.h"


// n! (0 for n >= p), p the prime mod of mint, an NTT-friendly static_modint such as modint998244353
// (not 10^9 + 7), from a table of (k v)! for v = 2^log_v and every k v < p, built in
// O(v log v + (p / v) log p) from g_d(x) = (x + 1) ... (x + d) at x = i v, i <= d, a polynomial in
// i: ShiftOfSamplingPoints doubles d up to v, as g_2d(x) = g_d(x) g_d(x + d), then extends i to
// every block below p. A query takes up to v / 4 multiplications and an inverse. For p = 998244353
// (7 <= log_v <= 16), log_v = 14 builds in 6 ms, for a few queries; log_v = 11 in 25 ms, then 1e5
// queries take 30 ms, 55 if each is half a block from the table.
template <class mint>
class LargeFactorial {
public:
  int log_v;
  std::vector<mint> table;  // (k v)!

  explicit LargeFactorial(int log_v) : log_v(log_v) {
    const int v = 1 << log_v, k_max = (mint::mod() - 1) >> log_v;
    const mint iv = mint(v).inv();
    std::vector<mint> g = {1, v + 1};
    for (int d = 1; d < v; d *= 2) {
      const std::vector<mint> a = ShiftOfSamplingPoints(g, mint(d + 1), d);
      const std::vector<mint> b = ShiftOfSamplingPoints(g, d * iv, 2 * d + 1);
      g.insert(g.end(), a.begin(), a.end());
      for (int i = 0; i <= 2 * d; i++) g[i] *= b[i];
    }
    if (k_max > v + 1) {
      const std::vector<mint> a = ShiftOfSamplingPoints(g, mint(v + 1), k_max - v - 1);
      g.insert(g.end(), a.begin(), a.end());
    }
    table.resize(k_max + 1);
    table[0] = 1;
    for (int k = 0; k < k_max; k++) table[k + 1] = table[k] * g[k];
  }

  // n!, from the nearer of (k v)! and ((k + 1) v)!.
  mint Factorial(uint64_t n) const {
    if (n >= uint32_t(mint::mod())) return 0;
    const uint32_t k = n >> log_v, x = k << log_v;
    if (2 * (n - x) <= 1u << log_v || k + 1 == table.size()) return table[k] * Product(x, n);
    return table[k + 1] / Product(n, x + (1 << log_v));
  }

  // (x + 1) ... y for x <= y < p: the factors x + j and y + 1 - j pair up to x (y + 1) +
  // j (y - x + 1 - j), so half as many are multiplied, in four chains as each waits on the last.
  static mint Product(uint64_t x, uint64_t y) {
    const uint64_t mod = mint::mod(), s = y - x + 1, a = x * (y + 1) % mod;
    uint64_t p = 1, q = s % 2 ? 1 : x + s / 2, r = 1, t = 1, j = 1;
    for (; 2 * j + 6 < s; j += 4) {
      p = p * (a + j * (s - j)) % mod, q = q * (a + (j + 1) * (s - j - 1)) % mod;
      r = r * (a + (j + 2) * (s - j - 2)) % mod, t = t * (a + (j + 3) * (s - j - 3)) % mod;
    }
    for (; 2 * j < s; j++) p = p * (a + j * (s - j)) % mod;
    return mint(p * q % mod * (r * t % mod));
  }
};
