#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

#include <atcoder/convolution>


// The product of the polynomials fs, for mint an NTT-friendly static_modint such as modint998244353
// (not 10^9 + 7), in O(D log D log k) for k polynomials of total length D: the two shortest are
// multiplied first. A product of length l + e just past a power of two l, as of two of 2^i + 1
// terms, takes a cyclic convolution of length l and its top e terms directly (for e^2 <= 16 l),
// taken off those they wrap onto: 230 ms for 5e5 linear factors.
template <class mint>
std::vector<mint> PolynomialProduct(std::vector<std::vector<mint>> fs) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  auto mul = [](std::vector<mint>& a, std::vector<mint>& b) {
    const int n = a.size(), m = b.size();
    if (std::min(n, m) <= 60) return atcoder::convolution(std::move(a), std::move(b));
    const int l = std::bit_floor(unsigned(n + m - 2)), e = n + m - 1 - l;
    if (int64_t(e) * e > 16 * l) return atcoder::convolution(std::move(a), std::move(b));
    std::vector<mint> top(e);
    for (int k = 0; k < e; k++) {
      for (int j = std::max(0, l + k - m + 1); j < n; j++) top[k] += a[j] * b[l + k - j];
    }
    for (int i = l; i < n; i++) a[i - l] += a[i];  // mod x^l - 1
    for (int i = l; i < m; i++) b[i - l] += b[i];
    a.resize(l), b.resize(l);
    atcoder::internal::butterfly(a);
    atcoder::internal::butterfly(b);
    for (int i = 0; i < l; i++) a[i] *= b[i];
    atcoder::internal::butterfly_inv(a);
    const mint inv = mint(l).inv();
    for (int i = 0; i < l; i++) a[i] *= inv;
    for (int k = 0; k < e; k++) a[k] -= top[k];
    a.insert(a.end(), top.begin(), top.end());
    return a;
  };
  using P = std::pair<int, int>;  // length, index
  std::priority_queue<P, std::vector<P>, std::greater<P>> q;
  for (int i = 0; i < (int)fs.size(); i++) q.emplace(fs[i].size(), i);
  if (q.empty()) return {1};
  while (q.size() > 1) {
    const int i = q.top().second;
    q.pop();
    const int j = q.top().second;
    q.pop();
    fs[i] = mul(fs[i], fs[j]);
    fs[j] = {};
    q.emplace(fs[i].size(), i);
  }
  return std::move(fs[q.top().second]);
}
