#pragma once

#include <vector>


// The Lyndon factorization of s, a string or a vector of integers, by Duval's algorithm in O(n)
// time: 0 = a[0] < a[1] < ... < a[k] = n, with s[a[i], a[i + 1]) Lyndon words in non-increasing
// order. The least rotation of s starts at the last a[i] < n in a = LyndonFactorization(s + s).
template <class S>
std::vector<int> LyndonFactorization(const S& s) {
  const int n = s.size();
  std::vector<int> a{0};
  for (int i = 0; i < n;) {
    // s[i, j) = w w ... w u: w a Lyndon word of length j - k, u a proper prefix of w.
    int j = i + 1, k = i;
    for (; j < n && s[k] <= s[j]; j++) k = s[k] < s[j] ? i : k + 1;
    while (i <= k) a.push_back(i += j - k);
  }
  return a;
}
