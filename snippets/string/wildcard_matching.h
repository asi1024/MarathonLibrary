#pragma once

#include <bit>
#include <string_view>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// w[i]: whether s[i, i + |t|) and t match, for |t| <= |s| and i in [0, |s| - |t|], a wildcard in
// either string matching any character, in seven NTTs of length bit_ceil(|s|): 35 ms for
// |s| = 2^19.
//
// With x = s[i + j] and y = t[j] as codes, and [x] = 0 for a wildcard, 1 otherwise, they match iff
// r[i] = sum over j of [x] [y] (x - y)^2 is 0: three correlations, added up before the one inverse
// transform. There are no false matches as r[i] <= d^2 |t| < 998244353, for d the largest
// difference of two codes: |t| < 1.5e6 for lowercase letters. With t reversed, r[i] is the term
// i + |t| - 1 of a convolution, which a cyclic one of length >= |s| does not wrap onto.
inline std::vector<bool> WildcardMatching(std::string_view s, std::string_view t,
                                          char wildcard = '*') {
  using mint = atcoder::modint998244353;
  const int n = s.size(), m = t.size(), size = std::bit_ceil(s.size());
  // a[k], b[k]: [x] x^k and [y] y^k.
  std::vector<std::vector<mint>> a(3, std::vector<mint>(size)), b = a;
  for (int i = 0; i < n; i++) {
    if (s[i] == wildcard) continue;
    const int x = static_cast<unsigned char>(s[i]);
    a[0][i] = 1, a[1][i] = x, a[2][i] = x * x;
  }
  for (int j = 0; j < m; j++) {
    if (t[j] == wildcard) continue;
    const int y = static_cast<unsigned char>(t[j]);
    b[0][m - 1 - j] = 1, b[1][m - 1 - j] = y, b[2][m - 1 - j] = y * y;
  }
  for (int k = 0; k < 3; k++) {
    atcoder::internal::butterfly(a[k]);
    atcoder::internal::butterfly(b[k]);
  }
  std::vector<mint>& r = a[0];
  for (int i = 0; i < size; i++) r[i] = r[i] * b[2][i] - 2 * a[1][i] * b[1][i] + a[2][i] * b[0][i];
  atcoder::internal::butterfly_inv(r);  // r times size, which is not 0 mod 998244353
  std::vector<bool> w(n - m + 1);
  for (int i = 0; i <= n - m; i++) w[i] = r[i + m - 1] == 0;
  return w;
}
