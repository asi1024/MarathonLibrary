#pragma once

#include <algorithm>
#include <random>
#include <utility>
#include <vector>


// The monic irreducible factors of f != 0 over F_p with their multiplicities, its leading
// coefficient dropped, for mint an atcoder modint of a prime modulus p (atcoder::modint after
// set_mod for a p known at run time), with naive arithmetic in expected O(n^3 + n^2 log n log p):
// 4 ms for n = 100.
//
// Square-free parts first: w = f / gcd(f, f') is the product of the factors of multiplicity not
// divisible by p, and gcds with the rest of f peel them off by multiplicity; what is left is
// h(x^p) = h(x)^p. Then Berlekamp on a square-free g = g_1 ... g_r: the v with deg v < deg g and
// v^p = v mod g, those with each v mod g_i in F_p, form a space of dimension r, the kernel of
// v -> v(x^p) - v. For a random such v, gcd(g, v^((p - 1) / 2) - 1) (gcd(g, v) for p = 2) is the
// product of the g_i where v is a nonzero square, about half of them.
template <class mint>
std::vector<std::pair<std::vector<mint>, int>> PolynomialFactorization(std::vector<mint> f) {
  using P = std::vector<mint>;
  const unsigned p = mint::mod();
  auto trim = [](P& a) {
    while (!a.empty() && a.back() == 0) a.pop_back();
  };
  // {q, r} with a = q b + r, for b trimmed and not 0.
  auto divmod = [&](P a, const P& b) {
    const int n = a.size(), m = b.size();
    const mint ib = b.back().inv();
    P q(std::max(n - m + 1, 0));
    for (int i = n - m; i >= 0; i--) {
      const mint c = q[i] = a[i + m - 1] * ib;
      for (int j = 0; j < m; j++) a[i + j] -= c * b[j];
    }
    a.resize(std::min(n, m - 1));
    trim(a);
    return std::pair{q, a};
  };
  auto mulmod = [&](const P& a, const P& b, const P& g) {
    if (a.empty() || b.empty()) return P{};
    P c(a.size() + b.size() - 1);
    for (size_t i = 0; i < a.size(); i++) {
      for (size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
    }
    return divmod(std::move(c), g).second;
  };
  auto pow = [&](P a, unsigned e, const P& g) {
    P r{1};
    for (; e > 0; e >>= 1, a = mulmod(a, a, g)) {
      if (e & 1) r = mulmod(r, a, g);
    }
    return r;
  };
  auto gcd = [&](P a, P b) {  // monic, for a != 0
    while (!b.empty()) a = divmod(a, b).second, std::swap(a, b);
    const mint c = a.back().inv();
    for (mint& x : a) x *= c;
    return a;
  };
  std::vector<std::pair<P, int>> res;
  std::mt19937 rng(1);
  auto berlekamp = [&](const P& g, int e) {
    const int n = g.size() - 1;
    // a[j][i] = [x^j] (x^(i p) - x^i) mod g; the basis vectors of its kernel are the v.
    std::vector<P> a(n, P(n));
    const P xp = pow({0, 1}, p, g);
    P t{1};
    for (int i = 0; i < n; i++) {
      for (size_t j = 0; j < t.size(); j++) a[j][i] = t[j];
      a[i][i] -= 1;
      t = mulmod(t, xp, g);
    }
    std::vector<int> pivot(n, -1);  // the row of a pivot column
    for (int col = 0, row = 0; col < n; col++) {
      int i = row;
      while (i < n && a[i][col] == 0) i++;
      if (i == n) continue;
      std::swap(a[i], a[row]);
      const mint c = a[row][col].inv();
      for (mint& x : a[row]) x *= c;
      for (i = 0; i < n; i++) {
        if (i == row || a[i][col] == 0) continue;
        const mint d = a[i][col];
        for (int j = col; j < n; j++) a[i][j] -= d * a[row][j];
      }
      pivot[col] = row++;
    }
    std::vector<P> basis;
    for (int col = 0; col < n; col++) {
      if (pivot[col] >= 0) continue;
      P v(n);
      v[col] = 1;
      for (int j = 0; j < n; j++) {
        if (pivot[j] >= 0) v[j] = -a[pivot[j]][col];
      }
      basis.push_back(v);
    }
    std::vector<P> parts{g};
    while (parts.size() < basis.size()) {
      P v(n);
      for (const P& b : basis) {
        const mint c = rng();
        for (int i = 0; i < n; i++) v[i] += c * b[i];
      }
      std::vector<P> next;
      for (const P& u : parts) {
        P h = divmod(v, u).second;
        if (p > 2) {
          h = pow(h, (p - 1) / 2, u);
          h.resize(std::max<size_t>(h.size(), 1));
          h[0] -= 1;
          trim(h);
        }
        const P d = gcd(u, h);
        if (1 < d.size() && d.size() < u.size()) {
          next.push_back(d), next.push_back(divmod(u, d).first);
        } else {
          next.push_back(u);
        }
      }
      parts = std::move(next);
    }
    for (P& u : parts) res.push_back({u, e});
  };
  auto square_free = [&](this auto&& self, const P& g, int e) -> void {
    if (g.size() <= 1) return;
    P dg(g.size() - 1);
    for (size_t i = 1; i < g.size(); i++) dg[i - 1] = g[i] * mint(i);
    trim(dg);
    P c = gcd(g, dg), w = divmod(g, c).first;
    for (int i = 1; w.size() > 1; i++) {  // w is the product of the factors of multiplicity >= i
      const P y = gcd(w, c), z = divmod(w, y).first;
      if (z.size() > 1) berlekamp(z, e * i);
      w = y, c = divmod(c, y).first;
    }
    if (c.size() == 1) return;
    P h;  // c(x) = h(x^p) = h(x)^p
    for (size_t i = 0; i < c.size(); i += p) h.push_back(c[i]);
    self(h, e * p);
  };
  trim(f);
  const mint c = f.back().inv();
  for (mint& x : f) x *= c;
  square_free(f, 1);
  return res;
}
