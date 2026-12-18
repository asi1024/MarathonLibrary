#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>


// S(n, k) = C(n, 0) + ... + C(n, k) mod a prime n_max < p < 2^30, for 0 <= n <= n_max, online,
// in O(n_max^2 / block) time and memory to build and O(block) per query; block = 2 n_max /
// sqrt(queries) was the fastest for n_max = queries = 2e5, 0.05 s in all.
// With P(n, x) = S(n, x - 1) and P(n, x) = 2^n - P(n, n + 1 - x), x is at most h = (n + 1) / 2,
// and a query sums the at most block / 2 terms from the nearest x of 0, h (where P = 2^(n - 1),
// less C(n - 1, h - 1) for n even) and the multiples of block, which the table holds for every n
// by P(n + 1, x) = 2 P(n, x) - C(n, x - 1) from P(2 x - 1, x) = 2^(2 x - 2). The table is built a
// row of x per n, independent steps that pipeline, and holds P(n, x) (x - 1)!, one product a step.
template <class mint>
class BinomialPrefixSum {
public:
  BinomialPrefixSum(int n_max, int block)
      : block(block), fact(n_max + 1), ifact(n_max + 1), pow2(n_max + 1), start(n_max + 2) {
    fact[0] = pow2[0] = 1;
    for (int i = 1; i <= n_max; i++) {
      fact[i] = fact[i - 1] * mint::raw(i), pow2[i] = pow2[i - 1] + pow2[i - 1];
    }
    ifact[n_max] = fact[n_max].inv();
    for (int i = n_max; i > 0; i--) ifact[i - 1] = ifact[i] * mint::raw(i);
    for (int n = 0; n <= n_max; n++) start[n + 1] = start[n] + (n + 1) / 2 / block;
    table.resize(start[n_max + 1]);
    for (int n = 1; n <= n_max; n++) {
      const mint* prev = table.data() + start[n - 1];
      mint* row = table.data() + start[n];
      const int count = start[n] - start[n - 1];
      for (int j = 0, x = block; j < count; j++, x += block) {
        row[j] = prev[j] + prev[j] - fact[n - 1] * ifact[n - x];
      }
      // A new x = (n + 1) / 2 for n = 2 x - 1.
      if (start[n + 1] - start[n] > count) row[count] = pow2[n - 1] * fact[(n - 1) / 2];
    }
  }

  // C(n, 0) + ... + C(n, k), for 0 <= n <= n_max and any k.
  mint Get(int n, int k) const {
    if (k < 0) return 0;
    if (k >= n) return pow2[n];
    const bool reflect = 2 * k >= n;
    const int x = reflect ? n - k : k + 1, h = (n + 1) / 2;
    const int lo = x / block * block, hi = std::min(lo + block, h);
    const mint v = x - lo <= hi - x ? P(n, lo) + Range(n, lo, x) : P(n, hi) - Range(n, x, hi);
    return reflect ? pow2[n] - v : v;
  }

private:
  int block;
  std::vector<mint> fact, ifact, pow2, table;
  std::vector<int64_t> start;  // P(n, j block) (j block - 1)! at table[start[n] + j - 1]

  // P(n, x) for x = 0, (n + 1) / 2 or a multiple of block below it.
  mint P(int n, int x) const {
    if (x == 0) return 0;
    if (2 * x - 1 == n) return pow2[n - 1];
    if (2 * x == n) return pow2[n - 1] - fact[n - 1] * ifact[x - 1] * ifact[x];
    return table[start[n] + x / block - 1] * ifact[x - 1];
  }

  // C(n, l) + ... + C(n, r - 1), the products summed 16 at a time in 64 bits.
  mint Range(int n, int l, int r) const {
    mint s = 0;
    for (int i = l; i < r; i += 16) {
      uint64_t t = 0;
      for (int j = i; j < std::min(i + 16, r); j++) {
        t += uint64_t(ifact[j].val()) * ifact[n - j].val();
      }
      s += mint(t);
    }
    return fact[n] * s;
  }
};
