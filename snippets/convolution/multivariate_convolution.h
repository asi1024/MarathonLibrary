#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// The product of f and g mod (x_1^n[0], ..., x_k^n[k - 1]), over a static_modint with an
// NTT-friendly modulus below 2^30, coefficient i_1 + i_2 n[0] + i_3 n[0] n[1] + ... at that index.
// In O(k N log N + k^2 N) time, N = prod n[i]: 3k NTTs of length L, 2N - 1 rounded up to a power
// of 2, and k^2 products at each of the L points; 8k L bytes.
//
// With rank(i) = sum over j < k - 1 of i / (n[0] ... n[j]), monomials i and j multiply to the
// monomial i + j exactly when no digit carries, that is when rank(i + j) = rank(i) + rank(j);
// otherwise rank(i + j) is larger by 1 to k - 1. So f and g are split by rank mod k and multiplied
// as polynomials in x and in t mod t^k - 1, and h[i] is the coefficient of x^i t^(rank(i) mod k).
template <class mint>
std::vector<mint> MultivariateConvolution(const std::vector<int>& n, const std::vector<mint>& f,
                                          const std::vector<mint>& g) {
  constexpr uint32_t MOD = mint::mod();
  static_assert(MOD < (1u << 30));
  static_assert((MOD - 1) % (1 << 8) == 0);
  const int k = std::max<int>(n.size(), 1), size = f.size();
  // Blocks of B positions for the pointwise products, a whole number of them.
  constexpr int B = 64;
  const int len = std::max<int>(std::bit_ceil(2u * size - 1), B);
  std::vector<int> rank(size);
  for (int i = 0; i < size; i++) {
    for (int j = 0, d = 1; j + 1 < k; j++) rank[i] += i / (d *= n[j]);
    rank[i] %= k;
  }
  std::vector<std::vector<mint>> a(k, std::vector<mint>(len)), b = a;
  for (int i = 0; i < size; i++) a[rank[i]][i] = f[i], b[rank[i]][i] = g[i];
  for (int t = 0; t < k; t++) {
    atcoder::internal::butterfly(a[t]);
    atcoder::internal::butterfly(b[t]);
  }
  // Pointwise products in t mod t^k - 1; a sum of 16 products of residues fits in 64 bits.
  std::vector<uint64_t> sum(k * B);
  for (int x0 = 0; x0 < len; x0 += B) {
    std::fill(sum.begin(), sum.end(), 0);
    for (int s = 0; s < k; s++) {
      for (int t = 0; t < k; t++) {
        uint64_t* c = sum.data() + (s + t < k ? s + t : s + t - k) * B;
        const mint* x = a[s].data() + x0;
        const mint* y = b[t].data() + x0;
        for (int i = 0; i < B; i++) c[i] += uint64_t(x[i].val()) * y[i].val();
      }
      if (s % 16 == 15) {
        for (auto& v : sum) v %= MOD;
      }
    }
    for (int t = 0; t < k; t++) {
      for (int i = 0; i < B; i++) a[t][x0 + i] = mint::raw(sum[t * B + i] % MOD);
    }
  }
  for (int t = 0; t < k; t++) atcoder::internal::butterfly_inv(a[t]);
  const mint inv = mint(len).inv();
  std::vector<mint> h(size);
  for (int i = 0; i < size; i++) h[i] = a[rank[i]][i] * inv;
  return h;
}
