#pragma once

#include <bit>
#include <utility>
#include <vector>

#include "snippets/set_power_series/subset_convolution.h"


// f(s) for a polynomial f and a set power series s on n elements, s[X] the coefficient of the set
// X, over a static_modint with MOD < 2^30, in O(2^n n^2 + |f| n): 90 ms for n = 20, |f| = 1e5.
//
// With c = s[0] and t = s - c, f(s) is the sum of f^(k)(c) t^k / k! over k <= n, as t^(n+1) = 0.
// So g_k = f^(k)(s) on the subsets of [0, n - k) has g_k[empty] = f^(k)(c) and, for X within
// [0, j), g_k[X + {j}] = (t_j g_(k+1))[X] with t_j[X] = s[X + {j}], as s = s' + x_j t_j and
// x_j^2 = 0: a subset convolution of size 2^j for each j < n - k, about 1.5 of size 2^n in all.
template <class mint>
std::vector<mint> SetPowerSeriesComposite(const std::vector<mint>& f, const std::vector<mint>& s) {
  const int n = std::countr_zero(s.size());
  const mint c = s[0];
  std::vector<mint> e(n + 1);  // [x^k] f(x + c) by Horner's rule, then f^(k)(c)
  for (int p = int(f.size()) - 1; p >= 0; p--) {
    for (int k = n; k > 0; k--) e[k] = e[k] * c + e[k - 1];
    e[0] = e[0] * c + f[p];
  }
  mint fact = 1;
  for (int k = 1; k <= n; k++) e[k] *= fact *= k;
  std::vector<mint> g{e[n]};
  for (int k = n - 1; k >= 0; k--) {
    std::vector<mint> h{e[k]};
    for (int j = 0; j < n - k; j++) {
      const std::vector<mint> t(s.begin() + (1 << j), s.begin() + (2 << j));
      const auto y = SubsetConvolution(t, std::vector<mint>(g.begin(), g.begin() + (1 << j)));
      h.insert(h.end(), y.begin(), y.end());
    }
    g = std::move(h);
  }
  return g;
}
