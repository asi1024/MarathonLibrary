#pragma once

#include <algorithm>
#include <bit>
#include <utility>
#include <vector>

#include "snippets/set_power_series/subset_convolution.h"


// The sums of w[X] (s^i)[X] over the sets X, for i < m, s a set power series on n elements, s[X]
// the coefficient of the set X, over a static_modint with MOD < 2^30, in O(2^n n^2 + m n): 90 ms
// for n = 20, m = 1e5.
//
// The transpose of f -> f(s) as computed in set_power_series_composite.h, run backwards from w.
// Its step g_k[X + {j}] = (t_j g_(k+1))[X] becomes y[Y] += the sum of x[X] t_j[X - Y] over the X
// within [0, j) containing Y, a subset convolution of the complements: reversed y = t_j times
// reversed x. What reaches g_k[empty] = f^(k)(c) is z[k], the sum of w[X] (t^k / k!)[X], with
// c = s[0] and t = s - c; the transposed Horner's rule takes the sums for the t^k to those for
// the s^i = (c + t)^i.
template <class mint>
std::vector<mint> SetPowerSeriesPowerProjection(const std::vector<mint>& s,
                                                const std::vector<mint>& w, int m) {
  const int n = std::countr_zero(s.size());
  std::vector<mint> z(n + 1), g = w;
  z[0] = w[0];
  for (int k = 0; k < n; k++) {
    std::vector<mint> h(1 << (n - k - 1));
    for (int j = 0; j < n - k; j++) {
      const std::vector<mint> t(s.begin() + (1 << j), s.begin() + (2 << j));
      std::vector<mint> x(g.begin() + (1 << j), g.begin() + (2 << j));
      std::reverse(x.begin(), x.end());
      x = SubsetConvolution(t, x);
      for (int y = 0; y < (1 << j); y++) h[y] += x[(1 << j) - 1 - y];
    }
    g = std::move(h);
    z[k + 1] = g[0];
  }
  mint fact = 1;
  for (int k = 1; k <= n; k++) z[k] *= fact *= k;
  const mint c = s[0];
  std::vector<mint> res(m);
  for (int i = 0; i < m; i++) {
    res[i] = z[0];
    for (int k = 0; k < n; k++) z[k] = z[k] * c + z[k + 1];
    z[n] *= c;
  }
  return res;
}
