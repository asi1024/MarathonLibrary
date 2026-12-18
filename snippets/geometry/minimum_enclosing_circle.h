#pragma once

#include <algorithm>
#include <random>
#include <utility>
#include <vector>


// A circle through (ax, ay) with centre (ax + ux / d, ay + uy / d), d > 0.
struct Circle {
  long long ax, ay, ux, uy, d;

  // 1 if p = (x, y) is outside, 0 on the circle, -1 inside: the sign of
  // d |p - a|^2 - 2 (p - a) . u = d (|p - centre|^2 - radius^2).
  int Side(long long x, long long y) const {
    x -= ax, y -= ay;
    const __int128 l = (__int128)d * (x * x + y * y), r = 2 * ((__int128)x * ux + (__int128)y * uy);
    return (l > r) - (l < r);
  }
};

// The minimum enclosing circle of n >= 1 points, by Welzl's randomised incremental algorithm in
// expected O(n). Exact for |x|, |y| <= 5e5: the centre is kept as a fraction, its numerators fit in
// int64_t and the comparisons of squared distances are made in __int128.
inline Circle MinimumEnclosingCircle(std::vector<std::pair<long long, long long>> ps) {
  std::shuffle(ps.begin(), ps.end(), std::mt19937(1));
  auto outside = [&](const Circle& c, int i) { return c.Side(ps[i].first, ps[i].second) > 0; };
  const int n = ps.size();
  Circle c = {ps[0].first, ps[0].second, 0, 0, 1};
  for (int i = 1; i < n; i++) {
    if (!outside(c, i)) continue;
    const auto [x, y] = ps[i];
    c = {x, y, 0, 0, 1};
    for (int j = 0; j < i; j++) {
      if (!outside(c, j)) continue;
      const long long bx = ps[j].first - x, by = ps[j].second - y;
      c = {x, y, bx, by, 2};
      for (int k = 0; k < j; k++) {
        if (!outside(c, k)) continue;
        // The circle through ps[i], ps[j] and ps[k]; d != 0, as some circle through ps[i] and
        // ps[j] encloses ps[k].
        const long long cx = ps[k].first - x, cy = ps[k].second - y;
        const long long b2 = bx * bx + by * by, c2 = cx * cx + cy * cy, d = 2 * (bx * cy - by * cx);
        const long long s = d > 0 ? 1 : -1;
        c = {x, y, s * (b2 * cy - c2 * by), s * (c2 * bx - b2 * cx), s * d};
      }
    }
  }
  return c;
}
