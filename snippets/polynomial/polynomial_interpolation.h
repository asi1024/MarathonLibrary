#pragma once

#include <algorithm>
#include <vector>

#include <atcoder/convolution>

#include "snippets/polynomial/multipoint_evaluation.h"


// The f of degree below n with f(x_i) = y_i for n distinct x_i, for mint an NTT-friendly
// static_modint such as modint998244353 (not 10^9 + 7), in O(n log^2 n): 95 ms for n = 2^17. f is
// the sum of w_i M / (x - x_i) for M = prod (x - x_i) and w_i = y_i / M'(x_i), the M'(x_i) by
// SubproductTree::Evaluate; its reverse N, the sum of w_i Q / (1 - x_i x), is N_l Q_r + N_r Q_l at
// a node of children l, r. These products give the transform of length 2b of N at a node of b
// points, the first half of the one of length 4b its parent needs, which SubproductTree::Double
// completes.
template <class mint>
std::vector<mint> PolynomialInterpolation(const std::vector<mint>& x, const std::vector<mint>& y) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  using Tree = SubproductTree<mint>;
  const int n = x.size();
  const Tree tree(x);
  const int s = tree.s;
  std::vector<mint> d(n);
  for (int i = 1; i <= n; i++) d[i - 1] = tree.root[n - i] * i;  // [x^i] M = root[n - i]
  const std::vector<mint> e = tree.Evaluate(d);
  std::vector<mint> w(2 * s), a;  // the transforms of length 2 of the leaves' N = w_i
  mint prod = 1;  // one inverse for all the 1 / e_i
  for (int i = 0; i < n; i++) w[2 * i] = prod, prod *= e[i];
  prod = prod.inv();
  for (int i = n - 1; i >= 0; i--) w[2 * i] = w[2 * i + 1] = y[i] * w[2 * i] * prod, prod *= e[i];
  std::vector<mint> f = {w[0]};
  for (int k = 0; 1 << k < s; k++) {
    const int b = 1 << k;
    const std::vector<mint>& q = tree.level[k];
    const std::vector<mint> z = Tree::Twist(2 * b, false);
    a.resize(2 * b);
    for (int j = 0; j < 2 * s; j += 4 * b) {
      for (int i = 0; i < 2 * b; i++) {
        w[j + i] = a[i] = w[j + i] * q[j + 2 * b + i] + w[j + 2 * b + i] * q[j + i];
      }
      if (2 * b < s) {
        Tree::Double(a, z, false);
        std::copy(a.begin(), a.end(), w.begin() + j + 2 * b);
        continue;
      }
      atcoder::internal::butterfly_inv(a);
      f.resize(s);
      for (int i = 0; i < s; i++) f[i] = a[i] * z[0];
    }
  }
  f.resize(n);
  std::reverse(f.begin(), f.end());
  return f;
}
