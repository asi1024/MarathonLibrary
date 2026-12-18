#pragma once

#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// The convolution of a and b mod 998244353 past the result length 2^23 of atcoder::convolution,
// for n, m <= 2^26. a and b are cut into blocks of 2^22, each transformed once at length 2^23 by
// atcoder::internal::butterfly; a block of the result, twice as long, is the inverse transform of
// the sum of the products of the pairs of blocks that land on it, and overlaps the next one. For
// n = m = 2^24: 15 transforms of 2^23 and 416 MiB, a and b being freed once transformed.
inline std::vector<atcoder::modint998244353> ConvolutionLarge(
    std::vector<atcoder::modint998244353> a, std::vector<atcoder::modint998244353> b) {
  using mint = atcoder::modint998244353;
  const int n = a.size(), m = b.size();
  if (n + m - 1 <= 1 << 23) return atcoder::convolution(std::move(a), std::move(b));
  constexpr int B = 1 << 22;
  auto split = [](std::vector<mint> v) {
    std::vector<std::vector<mint>> blocks;
    for (size_t i = 0; i < v.size(); i += B) {
      auto& block = blocks.emplace_back(2 * B);
      std::copy(v.begin() + i, v.begin() + std::min(v.size(), i + B), block.begin());
      atcoder::internal::butterfly(block);
    }
    return blocks;
  };
  const auto fa = split(std::move(a)), fb = split(std::move(b));
  const int na = fa.size(), nb = fb.size();
  std::vector<mint> c(n + m - 1), f(2 * B);
  const uint64_t scale = mint(2 * B).inv().val();
  for (int k = 0; k < na + nb - 1; k++) {
    const int lo = std::max(0, k - nb + 1), hi = std::min(k, na - 1);
    for (int t = 0; t < 2 * B; t++) {
      uint64_t sum = 0;  // at most 16 products below 2^60
      for (int i = lo; i <= hi; i++) sum += uint64_t(fa[i][t].val()) * fb[k - i][t].val();
      f[t] = sum % mint::mod() * scale;
    }
    atcoder::internal::butterfly_inv(f);
    const int len = std::min(2 * B, n + m - 1 - k * B);
    for (int t = 0; t < len; t++) c[k * B + t] += f[t];
  }
  return c;
}
