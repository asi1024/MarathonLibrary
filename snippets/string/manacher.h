#pragma once

#include <vector>


// The length of the longest palindrome centred at each of the 2n - 1 centres of s, in O(n):
// result[2i] is centred on s[i] and result[2i + 1] between s[i] and s[i + 1], so s[l, r) for l < r
// is a palindrome iff result[l + r - 1] >= r - l, and the longest centred at c is
// s[(c + 1 - result[c]) / 2, (c + 1 + result[c]) / 2). S is std::string or any random-access
// sequence.
template <class S>
std::vector<int> Manacher(const S& s) {
  const int m = 2 * int(s.size()) - 1;
  if (m < 0) return {};
  // r[i]: the radius of the longest palindrome t[i - r + 1, i + r) centred at i in
  // t = s[0] # s[1] # ... # s[n - 1], where # matches only itself. Inside a palindrome a centre
  // takes the radius of its mirror image while that stays strictly inside.
  std::vector<int> r(m);
  for (int i = 0, j = 0; i < m;) {
    while (j <= i && i + j < m && ((i + j) % 2 == 1 || s[(i - j) / 2] == s[(i + j) / 2])) j++;
    r[i] = j;
    int k = 1;
    for (; k < j && k + r[i - k] < j; k++) r[i + k] = r[i - k];
    i += k, j -= k;
  }
  // The palindrome of t ends on a # exactly when i + r - 1 is odd; s has one character fewer.
  for (int i = 0; i < m; i++) r[i] -= (i + r[i] - 1) % 2;
  return r;
}
