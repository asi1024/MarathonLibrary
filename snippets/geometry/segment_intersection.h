#pragma once

#include <algorithm>
#include <utility>


// How the segments ab and cd meet, ends included: 1 if they cross, at a point inside both; 0 if
// they only touch, at an end of one of them or along a line; -1 if they share no point. So > 0
// tests for a crossing, and >= 0 for any shared point. A segment may be a point. Exact for
// |x|, |y| <= 1e9: a cross product is at most 8e18 < 2^63.
//
// Example: whether the route p visits its points without crossing itself.
//
//   bool ok = true;
//   for (int i = 1; i < n; i++) {
//     for (int j = 1; j < i; j++) ok &= SegmentIntersection(p[j - 1], p[j], p[i - 1], p[i]) <= 0;
//   }

inline int SegmentIntersection(const std::pair<long long, long long>& a,
                               const std::pair<long long, long long>& b,
                               const std::pair<long long, long long>& c,
                               const std::pair<long long, long long>& d) {
  // The side of the line pq that r is on: 1 left, 0 on it, -1 right.
  auto side = [](const auto& p, const auto& q, const auto& r) {
    const long long s = (q.first - p.first) * (r.second - p.second) -
                        (q.second - p.second) * (r.first - p.first);
    return (s > 0) - (s < 0);
  };
  const int sa = side(c, d, a), sb = side(c, d, b), sc = side(a, b, c), sd = side(a, b, d);
  if (!(sa | sb | sc | sd)) {  // all on one line, where the order of the points is that of (x, y)
    const bool apart = std::max(a, b) < std::min(c, d) || std::max(c, d) < std::min(a, b);
    return apart ? -1 : 0;
  }
  // -1 if the ends of a segment are on opposite sides of the other, 0 if one is on its line.
  return -std::max(sa * sb, sc * sd);
}
