#pragma once

#include <cstdint>
#include <vector>


// A B mod MOD (below 2^30) for an n x m matrix A and an m x l matrix B of any uint64 entries,
// -x given as MOD - x, in O(n m l). A is packed by blocks of 3 rows and B by blocks of 8 columns,
// each k-major, so that a 3 x 8 block of the product stays in registers while k runs. A product of
// residues is below 2^60, so 16 of them and a 32-bit value fit in 64 bits: every 16 steps the high
// halves move to a second accumulator, and a sum is hi 2^32 + lo.
template <uint32_t MOD = 998244353>
std::vector<std::vector<uint64_t>> MatrixProduct(const std::vector<std::vector<uint64_t>>& a,
                                                 const std::vector<std::vector<uint64_t>>& b) {
  static_assert(MOD < (1u << 30));
  constexpr int H = 3, W = 8;
  constexpr uint64_t R = (uint64_t(1) << 32) % MOD;
  const int n = a.size(), m = b.size(), l = m ? b[0].size() : 0, m16 = (m + 15) / 16 * 16;
  std::vector<uint32_t> pa((n + H - 1) / H * H * m16), pb(m16 * ((l + W - 1) / W * W));
  for (int i = 0; i < n; i++) {
    for (int k = 0; k < m; k++) pa[(i / H * m16 + k) * H + i % H] = a[i][k] % MOD;
  }
  for (int k = 0; k < m; k++) {
    for (int j = 0; j < l; j++) pb[(j / W * m16 + k) * W + j % W] = b[k][j] % MOD;
  }
  std::vector c(n, std::vector<uint64_t>(l));
  for (int j0 = 0; j0 < l; j0 += W) {
    for (int i0 = 0; i0 < n; i0 += H) {
      const uint32_t *x = &pa[i0 * m16], *y = &pb[j0 * m16];
      uint64_t lo[H][W] = {}, hi[H][W] = {};
      for (int k0 = 0; k0 < m16; k0 += 16) {
        for (int k = k0; k < k0 + 16; k++) {
#pragma GCC unroll 8
          for (int r = 0; r < H; r++) {
#pragma GCC unroll 8
            for (int s = 0; s < W; s++) lo[r][s] += uint64_t(x[k * H + r]) * y[k * W + s];
          }
        }
#pragma GCC unroll 8
        for (int r = 0; r < H; r++) {
#pragma GCC unroll 8
          for (int s = 0; s < W; s++) hi[r][s] += lo[r][s] >> 32, lo[r][s] &= 0xffffffff;
        }
      }
      for (int r = 0; r < H && i0 + r < n; r++) {
        for (int s = 0; s < W && j0 + s < l; s++) {
          c[i0 + r][j0 + s] = (hi[r][s] % MOD * R + lo[r][s]) % MOD;
        }
      }
    }
  }
  return c;
}

// A^k mod MOD for a square matrix A, by O(log k) products.
template <uint32_t MOD = 998244353>
std::vector<std::vector<uint64_t>> MatrixPow(std::vector<std::vector<uint64_t>> a, uint64_t k) {
  const int n = a.size();
  std::vector r(n, std::vector<uint64_t>(n));
  for (int i = 0; i < n; i++) r[i][i] = 1;
  for (; k > 0; k >>= 1) {
    if (k & 1) r = MatrixProduct<MOD>(r, a);
    if (k > 1) a = MatrixProduct<MOD>(a, a);
  }
  return r;
}
