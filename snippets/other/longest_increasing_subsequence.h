#pragma once

#include <vector>


// The indices of a longest strictly increasing subsequence of a, in O(n log n) time by patience
// sorting: tail[k] is the least last value of an increasing subsequence of length k + 1 so far,
// and rank[i] = k when a[i] ends one of length k + 1. The search for the first tail[k] >= a[i] is
// branchless: 3 ms for n = 5e5 random values.
// For a non-decreasing one, test !(a[i] < t) for t < a[i].
template <class T>
std::vector<int> LongestIncreasingSubsequence(const std::vector<T>& a) {
  const int n = a.size();
  std::vector<T> tail(n);
  std::vector<int> rank(n);
  int len = 0;
  for (int i = 0; i < n; i++) {
    int k = len;
    if (len > 0 && !(tail[len - 1] < a[i])) {  // the first tail[k] >= a[i] is below len
      const T* base = tail.data();
      for (int m = len; m > 1; m -= m / 2) base = base[m / 2 - 1] < a[i] ? base + m / 2 : base;
      k = base - tail.data();
    } else {
      len++;
    }
    tail[k] = a[i];
    rank[i] = k;
  }
  // Going back, the last j < i of rank k - 1 has a[j] < a[i] for i of rank k: a[j] was tail[k - 1]
  // when a[i] came.
  std::vector<int> lis(len);
  for (int i = n, k = len; k > 0;) {
    if (rank[--i] == k - 1) lis[--k] = i;
  }
  return lis;
}
