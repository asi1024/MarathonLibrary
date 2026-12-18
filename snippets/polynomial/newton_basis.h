#pragma once

#include <algorithm>
#include <vector>

#include <atcoder/convolution>

#include "snippets/polynomial/multipoint_evaluation.h"


// b with f = the sum of b_i (x - p_0) ... (x - p_{i-1}), for |p| = |f|, the p_i not necessarily
// distinct, and mint an NTT-friendly static_modint such as modint998244353 (not 10^9 + 7), in
// O(n log^2 n): 65 ms for n = 2^17. With the left points l and right r of a node, f = f_l + M_l f_r
// for deg f_l < |l|, and f / M = f_r / M_r + (f_l / M_l) / M_r. So in the descent of
// SubproductTree::Evaluate, t_r is the first |r| terms of t_v, t_l the terms |r|, ..., |v| - 1 of
// t_v Q_r, and t is b_i at leaf i.
template <class mint>
std::vector<mint> ToNewtonBasis(const std::vector<mint>& f, const std::vector<mint>& p) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const SubproductTree<mint> tree(p);
  const int s = tree.s;
  std::vector<mint> t = tree.Top(f), a;
  for (int k = tree.level.size() - 1; k >= 0; k--) {
    const int b = 1 << k;
    const mint* q = tree.level[k].data();
    const mint inv = mint(2 * b).inv();
    a.resize(2 * b);
    for (int j = 0; j < s; j += 2 * b) {
      std::copy(t.begin() + j, t.begin() + j + 2 * b, a.begin());
      std::copy(a.begin(), a.begin() + b, t.begin() + j + b);
      atcoder::internal::butterfly(a);
      for (int i = 0; i < 2 * b; i++) a[i] *= q[2 * j + 2 * b + i];
      atcoder::internal::butterfly_inv(a);
      for (int i = 0; i < b; i++) t[j + i] = a[b + i] * inv;
    }
  }
  t.resize(f.size());
  return t;
}
