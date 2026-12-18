#pragma once

#include <algorithm>
#include <bit>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>

#include "snippets/polynomial/fps_inv.h"


// The subproduct tree of points p_0, ..., p_{m-1} padded with zeros to s = bit_ceil(m), for mint an
// NTT-friendly static_modint such as modint998244353 (not 10^9 + 7). level[k] holds, for each block
// of b = 2^k points, the transform of length 2b of Q = prod (1 - p_i x), the reverse of
// M = prod (x - p_i); root is Q of all the points. The transform of length 4b of P is that of
// length 2b of P mod x^2b - 1, here the product of the children's, then that of
// z^i [x^i] (P mod x^2b + 1), z a 4b-th root of unity: so a level takes butterflies of total
// length 2s.
//
// Evaluate(f) is the transposed (Tellegen) algorithm, which divides only once, in Top: t_v, the
// coefficients of x^-1, ..., x^-|v| of f / M_v, gives t_c of a child c as the terms |d|, ...,
// |v| - 1 of t_v Q_d, d its sibling, and is f(p_i) at leaf i. A cyclic product of length 2b does
// not wrap onto that upper half; twice its transform of length b is the first half of the one of
// length 2b minus that of the lower half less the upper, which the second half gives by an
// inverse butterfly and a butterfly of length b: again 2s a level. For n = m = 2^17, 70 ms: 25
// to build, 17 in Top, 26 in the descent.
//
// Example: f(p[0]), ..., f(p[m - 1]) for a polynomial f[0] + f[1] x + ...
//
//   using mint = atcoder::modint998244353;
//   std::vector<mint> y = SubproductTree<mint>(p).Evaluate(f);  // std::vector<mint> f, p

template <class mint>
class SubproductTree {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);

public:
  int m, s;
  std::vector<std::vector<mint>> level;
  std::vector<mint> root;

  explicit SubproductTree(const std::vector<mint>& p) : m(p.size()), s(std::bit_ceil(p.size())) {
    std::vector<mint> q(2 * s, 1), a;
    for (int i = 0; i < m; i++) q[2 * i] = 1 - p[i], q[2 * i + 1] = 1 + p[i];
    root = {1, q[0] - 1};
    for (int b = 1; b < s; b *= 2) {
      level.push_back(q);
      const std::vector<mint>& c = level.back();
      const std::vector<mint> z = Twist(2 * b, false);
      a.resize(2 * b);
      for (int j = 0; j < 2 * s; j += 4 * b) {
        for (int i = 0; i < 2 * b; i++) q[j + i] = a[i] = c[j + i] * c[j + 2 * b + i];
        if (2 * b < s) {
          Double(a, z, true);
          std::copy(a.begin(), a.end(), q.begin() + j + 2 * b);
          continue;
        }
        atcoder::internal::butterfly_inv(a);
        root.resize(s + 1);
        for (int i = 0; i < s; i++) root[i] = a[i] * z[0];
        root[s] = root[0] - 1, root[0] = 1;  // Q mod x^s - 1 has 1 + [x^s] Q at x^0
      }
    }
  }

  // z^i / n for i < n, z a primitive 2n-th root of unity, or its inverse.
  static std::vector<mint> Twist(int n, bool inverse) {
    mint z = mint(atcoder::internal::primitive_root<mint::mod()>).pow((mint::mod() - 1) / (2 * n));
    if (inverse) z = z.inv();
    std::vector<mint> v(n, mint(n).inv());
    for (int i = 1; i < n; i++) v[i] = v[i - 1] * z;
    return v;
  }

  // The second half of the transform of length 4b of P into a, the first half, for P of degree
  // below 2b, or of degree 2b with P(0) = 1 if wrap; z = Twist(2b, false).
  static void Double(std::vector<mint>& a, const std::vector<mint>& z, bool wrap) {
    atcoder::internal::butterfly_inv(a);
    for (size_t i = 0; i < a.size(); i++) a[i] *= z[i];
    if (wrap) a[0] = 2 - a[0];  // the constant term of P mod x^2b + 1 is 1 - [x^2b] P
    atcoder::internal::butterfly(a);
  }

  // t of the root: the terms |f| - s, ..., |f| - 1 of rev(f) / Q mod x^|f|, zero below 0.
  std::vector<mint> Top(const std::vector<mint>& f) const {
    const int n = f.size();
    const std::vector<mint> r =
        atcoder::convolution(std::vector<mint>(f.rbegin(), f.rend()), FpsInv(root, n));
    std::vector<mint> t(s);
    for (int k = std::max(0, s - n); k < s; k++) t[k] = r[n - s + k];
    return t;
  }

  // f(p_i) for each i, in O(|f| log |f| + m log^2 m).
  std::vector<mint> Evaluate(const std::vector<mint>& f) const {
    std::vector<mint> t = Top(f), u(s), a;
    atcoder::internal::butterfly(t);
    for (int k = level.size() - 1; k >= 0; k--) {
      const int b = 1 << k;
      const std::vector<mint> h = Twist(b, true);
      a.resize(b);
      for (int j = 0; j < s; j += 2 * b) {
        for (int side = 0; side < 2; side++) {
          const mint* q = level[k].data() + 2 * j + 2 * b * (1 - side);
          for (int i = 0; i < b; i++) a[i] = t[j + b + i] * q[b + i];
          atcoder::internal::butterfly_inv(a);
          for (int i = 0; i < b; i++) a[i] *= h[i];
          atcoder::internal::butterfly(a);
          for (int i = 0; i < b; i++) u[j + side * b + i] = t[j + i] * q[i] - a[i];  // times 2
        }
      }
      t.swap(u);
    }
    const mint inv = mint(s).inv();
    t.resize(m);
    for (mint& x : t) x *= inv;
    return t;
  }
};
