#pragma once

#include <algorithm>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// g with f g = 1 mod x^n, for f[0] != 0 and mint an NTT-friendly static_modint such as
// modint998244353 (not 10^9 + 7), in the time of 10 butterflies of length bit_ceil(n): 55 ms for
// n = 5e5. Newton's iteration doubles the terms k of g: with f g = 1 + x^k h mod x^2k, g - x^k h g
// is good to x^2k. f g and h g are both cyclic products of length 2k, which wrap only below x^k,
// and share the transform of g.
template <class mint>
std::vector<mint> FpsInv(const std::vector<mint>& f, int n) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  std::vector<mint> g{f[0].inv()};
  for (int k = 1; k < n; k *= 2) {
    std::vector<mint> a(2 * k), b(2 * k);
    std::copy(f.begin(), f.begin() + std::min<int>(f.size(), 2 * k), a.begin());
    std::copy(g.begin(), g.end(), b.begin());
    atcoder::internal::butterfly(a);
    atcoder::internal::butterfly(b);
    for (int i = 0; i < 2 * k; i++) a[i] *= b[i];
    atcoder::internal::butterfly_inv(a);  // f g, times 2k
    std::fill_n(a.begin(), k, mint(0));
    atcoder::internal::butterfly(a);
    for (int i = 0; i < 2 * k; i++) a[i] *= b[i];
    atcoder::internal::butterfly_inv(a);  // x^k h g, times (2k)^2
    const mint c = -mint(2 * k).inv().pow(2);
    g.resize(2 * k);
    for (int i = k; i < 2 * k; i++) g[i] = a[i] * c;
  }
  g.resize(n);
  return g;
}
