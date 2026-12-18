#pragma once

#include <algorithm>
#include <bit>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// For L = len a power of two, at most 2^21, the transforms of length 4L of Q_d for d < log2 L,
// where k = 2^d and Q_d(x^k, y) = the product over w^k = 1 of y - g(w x), mod x^L (g[0] taken as
// 0): monic of degree k in y, m = L / k terms in x, and Q_d(0, y) = y^k. Q_d is stored as a
// polynomial in t, x = t and y = t^2m, in 2k rows of 2m: products of two never carry from one
// row to the next, and x -> -x is t -> -t, which swaps the two points of each pair in
// butterfly's bit-reversed order. So Q_d+1(x^2, y) = Q_d(x, y) Q_d(-x, y) is the inverse
// transform of length 2L of the products of the pairs, its row y^2k, the constant 1, wrapped
// around onto x^0 y^0, which is 0. 34 MiB for L = 2^17.
template <class mint>
std::vector<std::vector<mint>> FpsGraeffeTransforms(const std::vector<mint>& g, int len) {
  std::vector<std::vector<mint>> transforms;
  std::vector<mint> q(4 * len);
  for (int i = 1; i < std::min<int>(g.size(), len); i++) q[i] = -g[i];
  q[2 * len] = 1;
  const mint c = mint(2 * len).inv();
  for (int m = len; m > 1; m /= 2) {
    atcoder::internal::butterfly(q);
    transforms.push_back(q);
    if (m == 2) break;
    for (int i = 0; i < 2 * len; i++) q[i] = q[2 * i] * q[2 * i + 1] * c;
    q.resize(2 * len);
    atcoder::internal::butterfly_inv(q);
    q[0] = 0;
    for (int i = 0; i < 2 * len; i += m) std::fill_n(q.begin() + i + m / 2, m / 2, mint(0));
    q.resize(4 * len);
    q[2 * len] = 1;
  }
  return transforms;
}

// f(g(x)) mod x^n for g[0] = 0 and mint an NTT-friendly static_modint such as modint998244353 (not
// 10^9 + 7), by Kinoshita and Li in O(n log^2 n), the time of 3 log2 L butterflies of length 4L,
// L = bit_ceil(n): 240 ms for n = 2^17. A nonzero g[0] is ignored: for a polynomial f and c = g[0],
// f(g) = f(x + c) at g - c is FpsComposition(TaylorShift(f, c), g, n), of taylor_shift.h. f(g(x))
// is the coefficient of y^-1 in f(y) / (y - g(x)) in powers of 1/y, and
// f / Q_d(x, y) = f / Q_d+1(x^2, y) Q_d(-x, y): the coefficients P_d of y^-k .. y^-1 in the first
// are those of y^k .. y^2k-1 in P_d+1(x^2, y) Q_d(-x, y), up from P_log2L = f, Q_log2L being y^L.
// That is a product with the kept transform of Q_d, pairs swapped, whose wrap-around falls below
// y^k; and P(x^2, y) at length 4L is P at length 2L, each point taken twice.
template <class mint>
std::vector<mint> FpsComposition(const std::vector<mint>& f, const std::vector<mint>& g, int n) {
  static_assert((mint::mod() - 1) % (1 << 8) == 0);
  const int len = std::bit_ceil(unsigned(n));
  auto transforms = FpsGraeffeTransforms(g, len);
  std::vector<mint> p(2 * len);
  for (int i = 0; i < std::min<int>(f.size(), len); i++) p[2 * i] = f[i];
  const mint c = mint(4 * len).inv();
  for (int m = 2; m <= len; m *= 2) {  // p: P_d+1 in rows of m, x^(m/2) and up zero
    std::vector<mint>& q = transforms.back();
    atcoder::internal::butterfly(p);
    for (int i = 0; i < 2 * len; i++) {
      const mint a = p[i] * c, b = q[2 * i];
      q[2 * i] = q[2 * i + 1] * a;
      q[2 * i + 1] = b * a;
    }
    atcoder::internal::butterfly_inv(q);
    p.assign(q.begin() + 2 * len, q.end());
    for (int i = 0; i < 2 * len; i += 2 * m) std::fill_n(p.begin() + i + m, m, mint(0));
    transforms.pop_back();
  }
  p.resize(n);
  return p;
}
