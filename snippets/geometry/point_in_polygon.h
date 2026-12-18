#pragma once

#include <utility>
#include <vector>


// Where p is: 1 inside the polygon, 0 on its boundary, -1 outside, in O(n). So > 0 tests for the
// inside, and >= 0 for the boundary too. The vertices go round in either direction, and the
// polygon need not be convex; if it crosses itself, a point is inside when a ray from it crosses
// the boundary an odd number of times. Exact for |x|, |y| <= 1e9: a cross product is at most
// 8e18 < 2^63.
inline int PointInPolygon(const std::vector<std::pair<long long, long long>>& polygon,
                          const std::pair<long long, long long>& p) {
  const int n = polygon.size();
  int ret = -1;
  for (int i = 0, j = n - 1; i < n; j = i++) {
    // The edge from its lower end a to its upper end b, seen from p.
    long long ax = polygon[j].first - p.first, ay = polygon[j].second - p.second;
    long long bx = polygon[i].first - p.first, by = polygon[i].second - p.second;
    if (ay > by) std::swap(ax, bx), std::swap(ay, by);
    if (ay > 0 || by < 0) continue;
    // c / (by - ay) is the x at which the edge crosses the horizontal line through p.
    const long long c = ax * by - ay * bx;
    if (c == 0 && ax * bx <= 0) return 0;
    if (c > 0 && by > 0) ret = -ret;  // it crosses the ray to the right, its upper end counting
  }
  return ret;
}
