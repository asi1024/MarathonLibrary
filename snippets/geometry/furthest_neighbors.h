#pragma once

#include <algorithm>
#include <utility>
#include <vector>


// For each vertex i of a convex polygon p, given in order round it either way, the index of a
// vertex furthest from it, in O(n log n). Exact for |x|, |y| <= 1e9: squared distances are at most
// 8e18 < 2^63.
inline std::vector<int> FurthestNeighbors(const std::vector<std::pair<long long, long long>>& p) {
  const int n = p.size();
  std::vector<int> f(n);
  auto dist = [&](int i, int j) {
    const auto& [x, y] = p[j < n ? j : j - n];
    return (p[i].first - x) * (p[i].first - x) + (p[i].second - y) * (p[i].second - y);
  };
  // Row i, the distances from p[i] to p[j mod n] for i < j < i + n, has its leftmost maximum in a
  // column that never decreases with i: for i < i' < j < j', the diagonals of the quadrilateral
  // cross, so |p_i p_j| + |p_i' p_j'| >= |p_i p_j'| + |p_i' p_j|. Divide and conquer over the rows
  // finds them; two pointers do not, as the distance need not be unimodal along the polygon.
  // The maxima of rows [r0, r1) lie in columns [c0, c1].
  auto solve = [&](this auto&& self, int r0, int r1, int c0, int c1) -> void {
    if (r0 == r1) return;
    const int i = (r0 + r1) / 2, end = std::min(c1, i + n - 1);
    int best = std::max(c0, i + 1);
    long long best_d = dist(i, best);
    for (int j = best + 1; j <= end; j++) {
      const long long d = dist(i, j);
      if (d > best_d) best_d = d, best = j;
    }
    f[i] = best < n ? best : best - n;
    self(r0, i, c0, best);
    self(i + 1, r1, best, c1);
  };
  solve(0, n, 1, 2 * n - 2);
  return f;
}
