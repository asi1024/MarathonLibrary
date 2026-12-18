#pragma once

#include <algorithm>
#include <bit>
#include <random>
#include <utility>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/internal_math>

#include "snippets/polynomial/fps_inv.h"
#include "snippets/polynomial/polynomial_division.h"
#include "snippets/polynomial/polynomial_gcd.h"


// The distinct roots of f != 0 in F_p, in no particular order, for mint an NTT-friendly
// static_modint such as modint998244353 (not 10^9 + 7), so that 16 | p - 1, in expected
// O(n log^2 n log p): 75 ms for 4000 roots. They are those of g = gcd(f, x^p - x), a product of
// distinct x - r. For a random a, h_j = (x + a)^((p - 1) / 2^j) mod g is a 2^j-th root of unity at
// each root r != -a, with h_j(r)^2 = h_(j-1)(r) and h_0(r) = 1: a part of g whose roots share
// h_(j-1)(r) = c is split by gcd with h_j - s for s^2 = c, about in half. One powering serves the
// levels j = 1..L, its h_j reduced mod each part on the way down.
template <class mint>
std::vector<mint> PolynomialRoots(std::vector<mint> f) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  using P = std::vector<mint>;
  constexpr int L = 4;
  const unsigned p = mint::mod();
  // (x + a)^(e >> i) mod g for i < L, g monic of degree s >= 2, by squarings with a Barrett
  // reduction: r^2 = q g + r' with rev(q) = rev(r^2) / rev(g) mod x^(s - 1), and r' = r^2 - q g
  // exact mod x^z - 1 for z >= s.
  auto pow = [&](mint a, unsigned e, const P& g) {
    const int s = g.size() - 1;
    const int z1 = std::bit_ceil(2u * s - 1), z2 = std::bit_ceil(unsigned(s));
    P ig = FpsInv(P(g.rbegin(), g.rend()), s - 1), gz(z2), sq(z1), h(z1), q(z2), r(s);
    ig.resize(z1);
    atcoder::internal::butterfly(ig);
    for (int i = 0; i <= s; i++) gz[i & (z2 - 1)] += g[i];
    atcoder::internal::butterfly(gz);
    const mint iz1 = mint(z1).inv(), iz2 = mint(z2).inv();
    for (int i = 0; i < z1; i++) ig[i] *= iz1;
    for (int i = 0; i < z2; i++) gz[i] *= -iz2;
    std::vector<P> res(L);
    r[0] = 1;
    for (int bit = std::bit_width(e) - 1; bit >= 0; bit--) {
      std::fill(std::copy(r.begin(), r.end(), sq.begin()), sq.end(), mint(0));
      atcoder::internal::butterfly(sq);
      for (int i = 0; i < z1; i++) sq[i] *= sq[i] * iz1;
      atcoder::internal::butterfly_inv(sq);  // r^2
      std::fill(std::reverse_copy(sq.begin() + s, sq.begin() + 2 * s - 1, h.begin()), h.end(),
                mint(0));
      atcoder::internal::butterfly(h);
      for (int i = 0; i < z1; i++) h[i] *= ig[i];
      atcoder::internal::butterfly_inv(h);  // rev(q)
      std::fill(std::reverse_copy(h.begin(), h.begin() + s - 1, q.begin()), q.end(), mint(0));
      atcoder::internal::butterfly(q);
      for (int i = 0; i < z2; i++) q[i] *= gz[i];
      atcoder::internal::butterfly_inv(q);  // -q g mod x^z2 - 1
      for (int i = 0; i < 2 * s - 1; i++) q[i & (z2 - 1)] += sq[i];
      std::copy(q.begin(), q.begin() + s, r.begin());
      if (e >> bit & 1) {  // r = (x + a) r - r[s - 1] g
        const mint t = r[s - 1];
        for (int i = s - 1; i > 0; i--) r[i] = r[i - 1] + a * r[i] - t * g[i];
        r[0] = a * r[0] - t * g[0];
      }
      if (bit < L) res[bit] = r;
    }
    return res;
  };
  std::vector<mint> roots;
  std::mt19937 rng(1);
  const mint w = atcoder::internal::primitive_root<mint::mod()>;
  // The roots of g, with hs = {h_j, ..., h_L} mod g and h_(j-1) = w^(k (p - 1) / 2^(j - 1)) at its
  // roots but -a, for w a primitive root.
  auto split = [&](this auto&& self, const P& g, std::vector<P> hs, int k) -> void {
    if (g.size() <= 2) {
      if (g.size() == 2) roots.push_back(-g[0]);
      return;
    }
    if (hs.empty()) hs = pow(mint(rng()), (p - 1) / 2, g), k = 0;
    const int j = L + 1 - hs.size();
    P h = hs[0];
    h[0] -= w.pow(((p - 1) >> j) * k);
    const P u = PolynomialGcd(g, h)[0], v = PolynomialDivMod(g, u).first;
    for (auto [c, kc] : {std::pair{&u, k}, std::pair{&v, k + (1 << (j - 1))}}) {
      if (c->size() < 2) continue;
      std::vector<P> hc;
      for (size_t i = 1; i < hs.size(); i++) hc.push_back(PolynomialDivMod(hs[i], *c).second);
      self(*c, hc, kc);
    }
  };
  while (f.back() == 0) f.pop_back();
  const mint c = f.back().inv();
  for (mint& x : f) x *= c;
  if (f.size() <= 2) {
    split(f, {}, 0);
    return roots;
  }
  P h = pow(0, p, f)[0];
  h[1] -= 1;
  split(PolynomialGcd(f, h)[0], {}, 0);
  return roots;
}
