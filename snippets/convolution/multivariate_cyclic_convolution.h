#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

#include <atcoder/internal_math>

#include "snippets/convolution/convolution_arbitrary_mod.h"


// The product of f and g mod (x_1^n[0] - 1, ..., x_k^n[k - 1] - 1) over a modint of a prime
// modulus p below 2^30, such as atcoder::modint, coefficient i_1 + i_2 n[0] + i_3 n[0] n[1] + ...
// at that index; every n[i] divides p - 1. With N = prod n[i], in O(N (sum of n[i] <= 64 +
// 2^l log N)) time, l being the number of n[i] > 64, at most 2 for N < 65^3.
//
// Along a small axis, n[i] <= 64, f and g are transformed by a direct DFT, there being an n[i]-th
// root of unity mod p. The large axes then hold independent cyclic convolutions, one for each
// point of the small axes; each is made a linear one by Kronecker substitution with 2 n[i] - 1
// places per axis, done by ConvolutionArbitraryMod, and folded back.
template <class mint>
std::vector<mint> MultivariateCyclicConvolution(const std::vector<int>& n, std::vector<mint> f,
                                                std::vector<mint> g) {
  constexpr int SMALL = 64;
  const int k = n.size(), size = f.size();
  const uint32_t p = mint::mod();
  const mint root = atcoder::internal::primitive_root_constexpr(p);
  // The DFT, or its inverse, of a along the small axes.
  std::vector<mint> buffer(size);
  std::vector<uint64_t> sum;
  auto dft = [&](std::vector<mint>& a, bool inverse) {
    for (int j = 0, s = 1; j < k; s *= n[j++]) {
      if (n[j] > SMALL) continue;
      std::vector<uint32_t> w(n[j]);  // the powers of an n[j]-th root of unity
      mint r = root.pow((p - 1) / n[j]), power = 1;
      if (inverse) r = r.inv();
      for (uint32_t& y : w) y = power.val(), power *= r;
      sum.resize(s);
      for (int hi = 0; hi < size; hi += s * n[j]) {
        for (int t = 0; t < n[j]; t++) {
          std::fill(sum.begin(), sum.end(), 0);
          for (int i = 0; i < n[j]; i++) {
            const uint32_t y = w[i * t % n[j]];
            const mint* x = a.data() + hi + i * s;
            for (int lo = 0; lo < s; lo++) sum[lo] += uint64_t(x[lo].val()) * y;
            // A sum of 16 products of residues fits in 64 bits.
            if (i % 16 == 15) {
              for (uint64_t& v : sum) v %= p;
            }
          }
          for (int lo = 0; lo < s; lo++) buffer[hi + t * s + lo] = sum[lo];
        }
      }
      a.swap(buffer);
    }
  };
  dft(f, false);
  dft(g, false);
  // pos[i]: the place of coefficient i in blocks of m, a block for each point of the small axes.
  std::vector<int> stride(k), pos = {0};
  int m = 1;
  for (int j = 0; j < k; j++) {
    if (n[j] > SMALL) stride[j] = m, m *= 2 * n[j] - 1;
  }
  int total = m;
  for (int j = 0; j < k; j++) {
    if (n[j] <= SMALL) stride[j] = total, total *= n[j];
  }
  for (int j = 0; j < k; j++) {
    const int s = pos.size();
    for (int d = 1; d < n[j]; d++) {
      for (int i = 0; i < s; i++) pos.push_back(pos[i] + d * stride[j]);
    }
  }
  std::vector<mint> a(total), b(total);
  for (int i = 0; i < size; i++) a[pos[i]] = f[i], b[pos[i]] = g[i];
  for (int x = 0; x < total; x += m) {
    if (m == 1) {
      a[x] *= b[x];
      continue;
    }
    // The inputs have digits below n[j], so places below (m + 1) / 2.
    const auto c = ConvolutionArbitraryMod(std::vector(a.begin() + x, a.begin() + x + (m + 1) / 2),
                                           std::vector(b.begin() + x, b.begin() + x + (m + 1) / 2));
    std::copy(c.begin(), c.end(), a.begin() + x);
  }
  for (int j = 0; j < k; j++) {
    if (n[j] <= SMALL) continue;
    const int s = stride[j] * n[j], period = stride[j] * (2 * n[j] - 1);
    for (int hi = 0; hi < total; hi += period) {
      for (int x = hi + s; x < hi + period; x++) a[x - s] += a[x];
    }
  }
  const mint inv = mint(total / m).inv();
  for (int i = 0; i < size; i++) f[i] = a[pos[i]] * inv;
  dft(f, true);
  return f;
}
