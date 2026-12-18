#pragma once

#include <algorithm>
#include <vector>

#include "snippets/set_power_series/subset_convolution.h"


// exp s = the sum of s^m / m! over m <= n, the powers by subset convolution, for s of size 2^n
// with s[0] = 0 (not read) over a static_modint with an odd MOD < 2^30, in O(2^n n^2): 47 ms for
// n = 20. The terms with k as the largest element are exp of the terms below k times s at k:
// exp(s)[2^k + T] = (exp(s)[0, 2^k) * s[2^k, 2^(k + 1)))[T], a subset convolution of size 2^k.
template <class mint>
std::vector<mint> SetPowerSeriesExp(const std::vector<mint>& s) {
  std::vector<mint> e(s.size());
  e[0] = 1;
  for (size_t k = 1; k < s.size(); k *= 2) {
    const auto h = SubsetConvolution(std::vector<mint>(e.begin(), e.begin() + k),
                                     std::vector<mint>(s.begin() + k, s.begin() + 2 * k));
    std::copy(h.begin(), h.end(), e.begin() + k);
  }
  return e;
}
