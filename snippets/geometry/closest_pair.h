#pragma once

#include <algorithm>
#include <climits>
#include <utility>
#include <vector>


// Indices {i, j}, i != j, of a closest pair among the points p (at least two), by divide and
// conquer in O(n log n). Exact for |x|, |y| <= 1e9: a squared distance is at most 8e18 < 2^63.
inline std::pair<int, int> ClosestPair(const std::vector<std::pair<long long, long long>>& p) {
  struct Point {
    long long x, y;
    int i;
  };
  const int n = p.size();
  std::vector<Point> a(n), buf(n);
  for (int i = 0; i < n; i++) a[i] = {p[i].first, p[i].second, i};
  std::sort(a.begin(), a.end(), [](const Point& s, const Point& t) { return s.x < t.x; });
  const auto by_y = [](const Point& s, const Point& t) { return s.y < t.y; };
  long long best = LLONG_MAX;
  std::pair<int, int> res;
  auto check = [&](const Point& s, const Point& t) {
    const long long dx = s.x - t.x, dy = s.y - t.y;
    if (dx * dx + dy * dy < best) best = dx * dx + dy * dy, res = {s.i, t.i};
  };
  // Leaves a[l, r) sorted by y. A pair across the split line x = mid closer than best lies in the
  // strip (x - mid)^2 < best, where in order of y each point meets at most a few before it. Up
  // to 8 points are checked pairwise.
  auto solve = [&](this auto&& self, int l, int r) -> void {
    if (r - l <= 8) {
      for (int i = l; i < r; i++) for (int j = l; j < i; j++) check(a[i], a[j]);
      std::sort(a.begin() + l, a.begin() + r, by_y);
      return;
    }
    const int m = (l + r) / 2;
    const long long mid = a[m].x;
    self(l, m), self(m, r);
    std::merge(a.begin() + l, a.begin() + m, a.begin() + m, a.begin() + r, buf.begin(), by_y);
    std::copy(buf.begin(), buf.begin() + (r - l), a.begin() + l);
    int k = 0;  // the strip so far in buf
    for (int i = l; i < r; i++) {
      if ((a[i].x - mid) * (a[i].x - mid) >= best) continue;
      for (int j = k - 1; j >= 0 && (a[i].y - buf[j].y) * (a[i].y - buf[j].y) < best; j--) {
        check(a[i], buf[j]);
      }
      buf[k++] = a[i];
    }
  };
  solve(0, n);
  return res;
}
