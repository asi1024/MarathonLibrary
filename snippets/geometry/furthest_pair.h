#pragma once

#include <utility>
#include <vector>

#include "snippets/geometry/convex_hull.h"


// Indices {i, j}, i != j, of two points of p at the greatest distance, for |p| >= 2, in
// O(n log n): rotating calipers on the convex hull. Exact for |x|, |y| <= 1e9: squared distances
// and cross products are at most 8e18 < 2^63.
inline std::pair<int, int> FurthestPair(const std::vector<std::pair<long long, long long>>& p) {
  const std::vector<int> h = ConvexHull(p);
  const int m = h.size();
  if (m == 1) return {0, 1};
  auto next = [&](int i) { return i + 1 == m ? 0 : i + 1; };
  // The cross product of edges (i, i + 1) and (j, j + 1).
  auto cross = [&](int i, int j) {
    const auto [ax, ay] = p[h[i]];
    const auto [bx, by] = p[h[next(i)]];
    const auto [cx, cy] = p[h[j]];
    const auto [dx, dy] = p[h[next(j)]];
    return (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
  };
  // For edge (i, i + 1), j moves on to the first vertex furthest from its line, where edge
  // (j, j + 1) has turned by pi or more. A furthest pair has parallel supporting lines through its
  // ends, and such a pair turns up as {i, j} from one end or the other.
  std::pair<int, int> best;
  long long best_d = -1;
  for (int i = 0, j = 1; i < m; i++) {
    while (cross(i, j) > 0) j = next(j);
    const auto [ax, ay] = p[h[i]];
    const auto [cx, cy] = p[h[j]];
    const long long d = (ax - cx) * (ax - cx) + (ay - cy) * (ay - cy);
    if (d > best_d) best_d = d, best = {h[i], h[j]};
  }
  return best;
}
