#pragma once

#include <array>
#include <bit>
#include <utility>
#include <vector>

#include <atcoder/convolution>

#include "snippets/polynomial/polynomial_division.h"


// {d, a, b} with a f + b g = d = gcd(f, g), d monic (all empty if f = g = 0) and, where positive,
// deg a < deg g - deg d and deg b < deg f - deg d, for mint an NTT-friendly static_modint such as
// modint998244353 (not 10^9 + 7), by the half-GCD in O(n log^2 n): 0.15 s for n = 5e4. The
// quotients of Euclid's algorithm on (a, b) down to half the degree of a depend only on the upper
// halves of a and b. A matrix m of polynomials taking (a, b) to consecutive remainders (c, d) is
// found from those, and m (a, b) is exact in cyclic products of length |c|.
template <class mint>
std::array<std::vector<mint>, 3> PolynomialGcd(std::vector<mint> f, std::vector<mint> g) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  using P = std::vector<mint>;
  using M = std::array<P, 4>;  // [[m0, m1], [m2, m3]]
  auto trim = [](P& a) {
    while (!a.empty() && a.back() == 0) a.pop_back();
  };
  // m v for v of 2 rows and N / 2 columns by shared transforms of length bit_ceil(len), exact when
  // every entry of m v has at most len terms.
  auto mul = [&]<size_t N>(const M& m, const std::array<P, N>& v, int len) {
    const int z = std::bit_ceil(unsigned(len));
    auto ntt = [&](const P& a) {
      P b(z);
      for (size_t i = 0; i < a.size(); i++) b[i & (z - 1)] += a[i];
      atcoder::internal::butterfly(b);
      return b;
    };
    M t;
    for (int i = 0; i < 4; i++) t[i] = ntt(m[i]);
    const mint iz = mint(z).inv();
    std::array<P, N> res;
    for (size_t c = 0; c < N / 2; c++) {
      const P x = ntt(v[c]), y = ntt(v[N / 2 + c]);
      for (int i = 0; i < 2; i++) {
        P& r = res[i * N / 2 + c];
        r.resize(z);
        for (int j = 0; j < z; j++) r[j] = (t[2 * i][j] * x[j] + t[2 * i + 1][j] * y[j]) * iz;
        atcoder::internal::butterfly_inv(r);
        trim(r);
      }
    }
    return res;
  };
  // One step of Euclid: v = (v1, v0 mod v1) and m = [[0, 1], [1, -q]] m; a short q term by term.
  auto step = [&](std::array<P, 2>& v, M& m) {
    P &a = v[0], &b = v[1];
    if (a.size() > b.size() + 32) {
      auto [q, r] = PolynomialDivMod(a, b);
      for (int j = 0; j < 2; j++) {
        const P t = atcoder::convolution(q, m[2 + j]);
        if (m[j].size() < t.size()) m[j].resize(t.size());
        for (size_t i = 0; i < t.size(); i++) m[j][i] -= t[i];
      }
      a = std::move(r);
    } else {
      const mint ib = b.back().inv();
      for (int s = int(a.size()) - int(b.size()); s >= 0; s--) {
        const mint c = a[s + b.size() - 1] * ib;
        for (size_t i = 0; i < b.size(); i++) a[s + i] -= c * b[i];
        for (int j = 0; j < 2; j++) {
          if (m[j].size() < m[2 + j].size() + s) m[j].resize(m[2 + j].size() + s);
          for (size_t i = 0; i < m[2 + j].size(); i++) m[j][s + i] -= c * m[2 + j][i];
        }
      }
    }
    for (P* x : {&a, &m[0], &m[1]}) trim(*x);
    std::swap(a, b), std::swap(m[0], m[2]), std::swap(m[1], m[3]);
  };
  // The m taking (a, b), |a| > |b|, to consecutive remainders (c, d) with |d| <= |a| / 2 < |c|.
  // With m = [[s, t], [s', t']], deg t' = deg a - deg c is the largest degree in m.
  auto hgcd = [&](this auto&& self, P a, P b) -> M {
    const int k = a.size() / 2;
    M m{P{1}, P{}, P{}, P{1}};
    if (int(b.size()) <= k) return m;
    if (k <= 128) {
      std::array<P, 2> v{std::move(a), std::move(b)};
      while (int(v[1].size()) > k) step(v, m);
      return m;
    }
    m = self(P(a.begin() + k, a.end()), P(b.begin() + k, b.end()));
    const int len = a.size() - m[3].size() + 1;
    std::array<P, 2> v = mul(m, std::array<P, 2>{std::move(a), std::move(b)}, len);
    if (int(v[1].size()) <= k) return m;
    step(v, m);
    if (int(v[1].size()) <= k) return m;
    const int j = 2 * k - int(v[0].size()) + 1;
    const M s = self(P(v[0].begin() + j, v[0].end()), P(v[1].begin() + j, v[1].end()));
    return mul(s, m, s[3].size() + m[3].size() - 1);
  };
  // The m taking v, |v0| > |v1| > 0, to (gcd, 0), applied to v.
  auto euclid = [&](this auto&& self, std::array<P, 2>& v) -> M {
    M m = hgcd(v[0], v[1]);
    v = mul(m, v, v[0].size() - m[3].size() + 1);
    if (v[1].empty()) return m;
    step(v, m);
    if (v[1].empty()) return m;
    const M s = self(v);
    return mul(s, m, s[3].size() + m[3].size() - 1);
  };
  trim(f), trim(g);
  const bool swapped = f.size() < g.size();
  if (swapped) std::swap(f, g);
  if (f.empty()) return {};
  std::array<P, 2> v{std::move(f), std::move(g)};
  M m{P{1}, P{}, P{}, P{1}};
  if (!v[1].empty()) step(v, m);  // now |v0| > |v1|
  if (!v[1].empty()) {
    const M s = euclid(v);
    m = mul(s, m, s[3].size() + m[3].size() - 1);
  }
  const mint c = v[0].back().inv();
  for (P* x : {&v[0], &m[0], &m[1]}) {
    for (mint& e : *x) e *= c;
  }
  if (swapped) std::swap(m[0], m[1]);
  return {v[0], m[0], m[1]};
}
