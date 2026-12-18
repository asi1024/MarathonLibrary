#pragma once

#include <algorithm>
#include <bit>
#include <vector>

#include <atcoder/convolution>


// The number of nondecreasing x_0, ..., x_(n-1) with lo_i <= x_i < hi_i, n >= 1, for mint an
// NTT-friendly static_modint such as modint998244353 (not 10^9 + 7), in O(s log^2 s),
// s = n + max hi - min lo: 240 ms for n = max hi = 131072. (Increasing x: count x_i - i.) With the
// bounds made monotone, these are the lattice paths from (0, lo_0) to (n, hi_(n-1) - 1) in which
// column c spans rows [lo_(c-1), hi_c - 1], x_c the row of the step right from column c. The region
// is cut into pieces bounded on one side only, from f, the number of paths to a point, on a segment
// to f on the next one: alternately above a row, bounded by hi, and, transposed, right of a column,
// bounded by lo.
template <class mint>
mint CountIncreasingSequences(std::vector<int> lo, std::vector<int> hi) {
  constexpr int K = 64;  // naive below
  const int n = lo.size();
  for (int i = 1; i < n; i++) lo[i] = std::max(lo[i], lo[i - 1]);
  for (int i = n - 1; i > 0; i--) hi[i - 1] = std::min(hi[i - 1], hi[i]);
  for (int i = 0; i < n; i++) {
    if (lo[i] >= hi[i]) return 0;
  }
  // Below, column c spans rows [lo_c, hi_c].
  lo.insert(lo.begin(), lo[0]);
  hi.push_back(hi.back());
  for (int& y : hi) y--;
  const int size = std::bit_ceil(unsigned(n + 2 + hi[n] - lo[0]));  // past every r + e - 1
  std::vector<mint> fact(size), ifact(size);
  fact[0] = 1;
  for (int i = 1; i < size; i++) fact[i] = fact[i - 1] * i;
  ifact[size - 1] = fact[size - 1].inv();
  for (int i = size - 1; i > 0; i--) ifact[i - 1] = ifact[i] * i;
  std::vector<std::vector<mint>> ft(32);  // transforms of the first 2^i factorials
  auto binom = [&](int c, int len) {  // C(c + d, c) for d < len
    std::vector<mint> b(len);
    for (int d = 0; d < len; d++) b[d] = fact[c + d] * ifact[c] * ifact[d];
    return b;
  };
  // f on column w - 1, from f on row 0 of the columns i < w spanning rows [0, h_i], h
  // nondecreasing, with nothing entering from the left above row 0. Cut at m, balancing columns
  // plus height: the left part, then the rectangle of rows [1, e] right of it, e = h_(m-1), then
  // the part above the rectangle.
  auto core = [&](this auto&& self, const int* h, const mint* f0, int w) -> std::vector<mint> {
    if (std::min(w, h[w - 1]) <= K) {
      std::vector<mint> g(h[w - 1] + 1);
      for (int i = 0; i < w; i++) {
        g[0] = f0[i];
        for (int j = 1; j <= h[i]; j++) g[j] += g[j - 1];
      }
      return g;
    }
    int m = 1;
    while (m < w - 1 && 2 * (m + h[m - 1]) < w + h[w - 1]) m++;
    const int r = w - m, e = h[m - 1];
    const std::vector<mint> left = self(h, f0, m);
    std::vector<mint> row(f0 + m, f0 + w), col(e + 1);  // f on row e and on column w - 1
    if (std::min(r, e) <= K) {
      for (int j = 1; j <= e; j++) {
        mint s = left[j];
        for (mint& x : row) s += x, x = s;
        col[j] = s;
      }
    } else {
      // Paths from below column k to column k' of row e number C(k' - k + e - 1, e - 1), and
      // from the left of row t to row j of column r - 1, C(r - 1 + j - t, r - 1): convolutions.
      // From the left of row t to column k of row e, C(k + e - t, k), and from below column k to
      // row j of column r - 1, C(r - 1 - k + j - 1, j - 1): as C(i + j, i) = (i + j)! / (i! j!),
      // middle products with the factorials, which a cyclic convolution of length r + e - 1
      // does not wrap onto, sharing the transform of the factorials.
      const int len = std::bit_ceil(unsigned(r + e - 1));
      std::vector<mint> u(len), v(len);
      std::vector<mint>& tf = ft[std::countr_zero(unsigned(len))];
      if (tf.empty()) {
        tf.assign(fact.begin(), fact.begin() + len);
        atcoder::internal::butterfly(tf);
      }
      for (int t = 0; t < e; t++) u[t] = left[t + 1] * ifact[e - 1 - t];
      for (int k = 0; k < r; k++) v[k] = row[k] * ifact[r - 1 - k];
      atcoder::internal::butterfly(u);
      atcoder::internal::butterfly(v);
      for (int i = 0; i < len; i++) u[i] *= tf[i], v[i] *= tf[i];
      atcoder::internal::butterfly_inv(u);
      atcoder::internal::butterfly_inv(v);
      const mint il = mint(len).inv();
      const std::vector<mint> a = atcoder::convolution(row, binom(e - 1, r));
      const std::vector<mint> d =
          atcoder::convolution(std::vector<mint>(left.begin() + 1, left.end()), binom(r - 1, e));
      for (int k = 0; k < r; k++) row[k] = a[k] + u[e - 1 + k] * il * ifact[k];
      for (int j = 1; j <= e; j++) col[j] = d[j - 1] + v[j + r - 2] * il * ifact[j - 1];
    }
    col[0] = f0[w - 1];
    std::vector<int> hu(h + m, h + w);
    for (int& y : hu) y -= e;
    const std::vector<mint> up = self(hu.data(), row.data(), r);
    col.insert(col.end(), up.begin() + 1, up.end());
    return col;
  };
  // Alternately, from f on row y over columns [p, q], q the last with lo_q <= y, f on column q
  // over rows [y, hi_q], bounded by hi only; then, transposed, f on row hi_q, bounded by lo only.
  int c = 0;
  auto last = [&](int y) {  // the last column c with lo_c <= y, for y nondecreasing
    while (c < n && lo[c + 1] <= y) c++;
    return c;
  };
  int y = lo[0], p = 0, q = last(y);
  std::vector<mint> f(q + 1, 1);
  std::vector<int> h;
  while (true) {
    h.resize(q - p + 1);
    for (int i = p; i <= q; i++) h[i - p] = hi[i] - y;
    f = core(h.data(), f.data(), q - p + 1);
    if (q == n) return f.back();
    const int z = hi[q];
    h.resize(z - y + 1);
    for (int k = 0; k <= z - y; k++) h[k] = last(y + k) - q;
    f = core(h.data(), f.data(), z - y + 1);
    p = q, q = last(z), y = z;
  }
}
