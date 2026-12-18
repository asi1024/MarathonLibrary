#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_exp.h"
#include "snippets/polynomial/fps_log.h"


// f^k mod x^n (f^0 = 1), for mint an NTT-friendly static_modint such as modint998244353 (not
// 10^9 + 7) with mod < 2^30, by FpsLog and FpsExp in 130 ms for n = 5e5: f = c x^d (1 + ...) gives
// c^k x^dk exp(k log(...)).
template <class mint>
std::vector<mint> FpsPow(const std::vector<mint>& f, uint64_t k, int n) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  std::vector<mint> g(n);
  if (k == 0) {
    if (n > 0) g[0] = 1;
    return g;
  }
  const int size = std::min<int>(f.size(), n);
  int d = 0;
  while (d < size && f[d] == 0) d++;
  if (d == size || (d > 0 && k > uint64_t(n - 1) / d)) return g;  // d k >= n
  const int shift = d * k, len = n - shift;
  const mint c = f[d], ic = c.inv(), mk = k;
  std::vector<mint> a(len);
  for (int i = 0; i < len && d + i < int(f.size()); i++) a[i] = f[d + i] * ic;
  a = FpsLog(a, len);
  for (mint& x : a) x *= mk;
  a = FpsExp(a, len);
  const mint ck = c.pow(k % (mint::mod() - 1));
  for (int i = 0; i < len; i++) g[shift + i] = a[i] * ck;
  return g;
}
