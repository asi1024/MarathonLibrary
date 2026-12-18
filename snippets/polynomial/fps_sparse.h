#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/number_theory/sqrt_mod.h"


// 1 / f, log f, exp f, f^k and sqrt f to n terms, for f given by its nonzero terms {i, f_i} in
// increasing order of i, K of them, in O(n K) time, 6 ms for n = 1e6 and K = 10, over a
// static_modint of a prime p < 2^30, p > n. Each solves a differential equation term by term:
// h = f^a satisfies f h' = a f' h, so with c = f_0,
//   c i h_i = sum over j > 0 of f_j ((a + 1) j - i) h_(i - j).

// g[i] += (the sum of (u[t] - i v[t]) g[i - e[t]] over the t with e[t] <= i) / i for i = 1, 2, ...
// in turn, for 0 < e[0] < e[1] < ..., with 1 / i = -floor(p / i) / (p mod i). The sums take 16
// products of residues in 64 bits before a reduction.
template <class mint>
void SparseFpsRecurrence(std::vector<mint>& g, const std::vector<int>& e,
                         const std::vector<mint>& u, const std::vector<mint>& v) {
  constexpr uint32_t MOD = mint::mod();
  static_assert(MOD < (1u << 30));
  const int n = g.size(), k = e.size();
  std::vector<mint> inv(n);
  for (int i = 1, active = 0; i < n; i++) {
    inv[i] = i == 1 ? 1 : -inv[MOD % i] * (MOD / i);
    while (active < k && e[active] <= i) active++;
    uint64_t a = 0, b = 0;
    for (int t = 0; t < active; t++) {
      const uint64_t x = g[i - e[t]].val();
      a += x * u[t].val(), b += x * v[t].val();
      if (t % 16 == 15) a %= MOD, b %= MOD;
    }
    g[i] += inv[i] * mint::raw(a % MOD) - mint::raw(b % MOD);
  }
}

// x^s h^a to n terms, s < n, for f = x^d h with h_0 = c given by its terms and g0 = c^a.
template <class mint>
std::vector<mint> SparseFpsPowShifted(const std::vector<std::pair<int, mint>>& f, mint a, mint g0,
                                      int s, int n) {
  const auto [d, c] = f[0];
  const mint ic = c.inv();
  std::vector<int> e;
  std::vector<mint> u, v;
  for (size_t t = 1; t < f.size(); t++) {
    e.push_back(f[t].first - d);
    v.push_back(f[t].second * ic);
    u.push_back(v.back() * (a + 1) * e.back());
  }
  std::vector<mint> g(n - s);
  g[0] = g0;
  SparseFpsRecurrence(g, e, u, v);
  g.insert(g.begin(), s, mint(0));
  return g;
}

// 1 / f, for f_0 != 0: f^-1.
template <class mint>
std::vector<mint> SparseFpsInv(const std::vector<std::pair<int, mint>>& f, int n) {
  if (n == 0) return {};
  return SparseFpsPowShifted(f, mint(-1), f[0].second.inv(), 0, n);
}

// log f, for f_0 = 1: f g' = f', so i g_i = i f_i - sum of f_j (i - j) g_(i - j).
template <class mint>
std::vector<mint> SparseFpsLog(const std::vector<std::pair<int, mint>>& f, int n) {
  std::vector<int> e;
  std::vector<mint> u, v, g(n);
  for (size_t t = 1; t < f.size(); t++) {
    const auto [i, c] = f[t];
    e.push_back(i), u.push_back(c * i), v.push_back(c);
    if (i < n) g[i] = c;
  }
  SparseFpsRecurrence(g, e, u, v);
  return g;
}

// exp f, for f_0 = 0: g' = f' g, so i g_i = sum of j f_j g_(i - j).
template <class mint>
std::vector<mint> SparseFpsExp(const std::vector<std::pair<int, mint>>& f, int n) {
  std::vector<int> e;
  std::vector<mint> u, g(n);
  for (const auto& [i, c] : f) e.push_back(i), u.push_back(c * i);
  if (n > 0) g[0] = 1;
  SparseFpsRecurrence(g, e, u, std::vector<mint>(e.size()));
  return g;
}

// f^k, with 0^0 = 1: x^(d k) h^k for f = x^d h.
template <class mint>
std::vector<mint> SparseFpsPow(const std::vector<std::pair<int, mint>>& f, uint64_t k, int n) {
  std::vector<mint> g(n);
  if (n == 0) return g;
  if (k == 0) g[0] = 1;
  if (k == 0 || f.empty() || uint64_t(f[0].first) > uint64_t(n - 1) / k) return g;
  const mint c = f[0].second.pow(k % (mint::mod() - 1));
  return SparseFpsPowShifted(f, mint(k), c, f[0].first * k, n);
}

// Some g with g^2 = f mod x^n, or an empty vector if there is none: x^(d / 2) h^(1 / 2) for
// f = x^d h, d even and h_0 a square.
template <class mint>
std::vector<mint> SparseFpsSqrt(const std::vector<std::pair<int, mint>>& f, int n) {
  if (f.empty() || f[0].first >= n) return std::vector<mint>(n);
  const int64_t r = SqrtMod(f[0].second.val(), mint::mod());
  if (f[0].first % 2 || r < 0) return {};
  return SparseFpsPowShifted(f, mint(2).inv(), mint(r), f[0].first / 2, n);
}
