#pragma once

#include <algorithm>
#include <array>
#include <numeric>
#include <utility>
#include <vector>

#include <atcoder/fenwicktree>


// LCS(s[0, a), t[b, c)) for the queries {a, b, c}, offline, for sequences such as std::string or
// std::vector<int>, in O(|s| |t| + (d |t| + q) log |t|) for d distinct a, by Tiskin's seaweeds
// (semi-local LCS): 18 ms for |s| = |t| = 1000 and q = 5e5.
//
// In the grid of s (rows) against t (columns), a strand enters at the top of each column j, as j,
// and at the left of each row, as -1; strands go down or right, and cross in a cell unless its
// characters match or they have crossed before. With h[j] the strand leaving the bottom of
// column j after the rows [0, a), the LCS is the number of j in [b, c) with h[j] < b: c - b less
// the strands of columns [b, c) that end in [b, c). For each a with queries, a sweep over c in
// their order counts these with a Fenwick tree on the strands that have ended.
template <class S>
std::vector<int> PrefixSubstringLcs(const S& s, const S& t,
                                    const std::vector<std::array<int, 3>>& queries) {
  const int m = s.size(), n = t.size(), q = queries.size();
  // The queries sorted by (a, c): by c, then stably by a.
  std::vector<int> order(q), sorted(q), result(q);
  std::iota(order.begin(), order.end(), 0);
  for (const int field : {2, 0}) {
    std::vector<int> start(std::max(m, n) + 2);
    for (const int i : order) start[queries[i][field] + 1]++;
    std::partial_sum(start.begin(), start.end(), start.begin());
    for (const int i : order) sorted[start[queries[i][field]]++] = i;
    order.swap(sorted);
  }
  std::vector<int> h(n);
  std::iota(h.begin(), h.end(), 0);
  for (int a = 0, k = 0; a <= m; a++) {
    if (a > 0) {
      int v = -1;  // the strand going right
      for (int j = 0; j < n; j++) {
        if (s[a - 1] == t[j] || h[j] < v) std::swap(h[j], v);
      }
    }
    if (k == q || queries[order[k]][0] != a) continue;
    atcoder::fenwick_tree<int> ended(n);
    for (int j = 0; k < q && queries[order[k]][0] == a; k++) {
      const int i = order[k], b = queries[i][1], c = queries[i][2];
      for (; j < c; j++) {
        if (h[j] >= 0) ended.add(h[j], 1);
      }
      result[i] = c - b - ended.sum(b, c);
    }
  }
  return result;
}
