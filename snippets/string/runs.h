#pragma once

#include <algorithm>
#include <array>
#include <vector>

#include <atcoder/string>

#include "snippets/data_structure/sparse_table.h"


// The runs {t, l, r} of s, a string or a vector of integers, sorted: s[l, r) has the least period
// t, r - l >= 2t, and neither end extends with that period. O(n log n) time: 14 ms for n = 2e5,
// half of it the suffix array. In the order of the characters in which s[r] < s[r - t] (the end
// of s counting as the smallest), every Lyndon root [i, i + t) of a run but one at l is the
// longest Lyndon word at i, which ends at the next smaller suffix (the Runs Theorem). Each such
// word extends right by the LCP of the suffixes at i and i + t; left, as far as a run needs, by
// one more LCP, then by scanning, at most t characters a run as l <= i <= l + t.
template <class S>
std::vector<std::array<int, 3>> Runs(const S& s) {
  const int n = s.size();
  const std::vector<int> sa = atcoder::suffix_array(s);
  std::vector<int> rank(n);
  for (int i = 0; i < n; i++) rank[sa[i]] = i;
  constexpr auto op = +[](int a, int b) { return std::min(a, b); };
  constexpr auto e = +[] { return 0; };
  const SparseTable<int, op, e> lcp(atcoder::lcp_array(s, sa));
  auto lce = [&](int i, int j) {
    return rank[i] < rank[j] ? lcp.Prod(rank[i], rank[j]) : lcp.Prod(rank[j], rank[i]);
  };
  // ends[o][i]: the next suffix smaller than that at i, or n, in the order of the characters for
  // o = 0 and its reverse for o = 1, so the end of the longest Lyndon word at i. For o = 1 a
  // suffix that is a prefix of another counts as the larger, so n is not one; the runs that end at
  // n are all found with o = 0.
  std::vector<int> ends[2] = {std::vector<int>(n), std::vector<int>(n)};
  for (int i = n - 1; i >= 0; i--) {
    for (int o = 0; o < 2; o++) {
      int j = i + 1;
      while (j < n && (rank[j] < rank[i]) == (o == 1)) j = ends[o][j];
      ends[o][i] = j;
    }
  }
  // Found left to right, each run once: a root inside the last run of its period is skipped.
  std::vector<int> last_r(n + 1, 0), start(n + 2, 0);
  std::vector<std::array<int, 3>> found;
  for (int i = 0; i < n; i++) {
    for (int o = 0; o < 2; o++) {
      const int j = ends[o][i], t = j - i;
      if ((o == 1 && j == n) || j <= last_r[t]) continue;
      // The run reaches r on the right and, if it is one, i - need or further on the left.
      const int r = j + (j < n && s[i] == s[j] ? lce(i, j) : 0), need = 2 * t - (r - i);
      if (need > 0 && (need > i || s[i - 1] != s[j - 1] || lce(i - need, j - need) < need)) {
        continue;
      }
      int l = i - std::max(need, 0);
      while (l > 0 && s[l - 1] == s[l - 1 + t]) l--;
      found.push_back({t, l, r});
      last_r[t] = r;
      start[t + 1]++;
    }
  }
  // Sorted by t, stably: for each t they were found in order of l.
  for (int t = 1; t <= n; t++) start[t + 1] += start[t];
  std::vector<std::array<int, 3>> runs(found.size());
  for (const auto& x : found) runs[start[x[0]]++] = x;
  return runs;
}
