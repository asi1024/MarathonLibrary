#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>


// The number of points of b strictly inside the triangle a[i] a[j] a[k] (0 if it is degenerate),
// in O(1) after O(N (N + M) log M) preprocessing, for N points a and M points b. Exact for |x|,
// |y| <= 1e9: cross products fit in int64_t.
class PointsInTriangle {
public:
  using Point = std::pair<long long, long long>;

  // Sorts a in (x, y) order, which is x order once the plane is turned by an infinitesimal angle.
  // For i < j, cnt[i][j] counts the points of b strictly between a[i] and a[j] in that order and
  // strictly below the line a[i] a[j]; cnt[j][i] those after a[i] up to a[j] itself on or below
  // it; cnt[i][i] those at a[i]. With W(p, d) the number of points of b after p and below the line
  // through p of direction d, cnt[i][j] = W(a[i], a[j] - a[i]) - W(a[j], a[j] - a[i]), found by
  // binary search over the points of b after a[i] sorted by argument around it.
  PointsInTriangle(const std::vector<Point>& a, const std::vector<Point>& b)
      : n(a.size()), rank(n), pts(n), cnt(n * n) {
    std::vector<int> ord(n);
    std::iota(ord.begin(), ord.end(), 0);
    std::ranges::sort(ord, [&](int i, int j) { return a[i] < a[j]; });
    for (int i = 0; i < n; i++) rank[ord[i]] = i, pts[i] = a[ord[i]];
    std::vector<Point> dirs;
    for (int i = 0; i < n; i++) {
      const auto [x, y] = pts[i];
      dirs.clear();
      for (const auto& [p, q] : b) {
        if (Point{p, q} > pts[i]) dirs.push_back({p - x, q - y});
        cnt[i * n + i] += p == x && q == y;
      }
      // In the half-plane after the origin, arguments are ordered by cross products.
      std::ranges::sort(dirs, [](const Point& u, const Point& v) { return Cross(u, v) > 0; });
      for (int j = 0; j < n; j++) {
        if (j == i) continue;
        const Point d = j > i ? Point{pts[j].first - x, pts[j].second - y}
                              : Point{x - pts[j].first, y - pts[j].second};
        const int below = std::ranges::partition_point(dirs, [&](const Point& v) {
                            return Cross(d, v) < 0;
                          }) - dirs.begin();
        const int on_or_below = std::ranges::partition_point(dirs, [&](const Point& v) {
                                  return Cross(d, v) <= 0;
                                }) - dirs.begin();
        const int lo = std::min(i, j), hi = std::max(i, j), sign = i < j ? 1 : -1;
        cnt[lo * n + hi] += sign * below;
        cnt[hi * n + lo] += sign * on_or_below;
      }
    }
  }

  // With p < q < r and q above the line pr, the inside is below pq and qr and above pr; with q
  // below it, below pr and above pq and qr. cnt[r][.] counts the points of b at r: add them back.
  int Count(int i, int j, int k) const {
    int p = rank[i], q = rank[j], r = rank[k];
    if (p > q) std::swap(p, q);
    if (q > r) std::swap(q, r);
    if (p > q) std::swap(p, q);
    const long long s = Cross({pts[r].first - pts[p].first, pts[r].second - pts[p].second},
                              {pts[q].first - pts[p].first, pts[q].second - pts[p].second});
    if (s == 0) return 0;
    const int inside = s > 0 ? At(p, q) + At(q, r) - At(r, p) : At(p, r) - At(q, p) - At(r, q);
    return inside + At(r, r);
  }

private:
  int n;
  std::vector<int> rank;
  std::vector<Point> pts;
  std::vector<int> cnt;

  static long long Cross(const Point& u, const Point& v) {
    return u.first * v.second - u.second * v.first;
  }
  int At(int i, int j) const { return cnt[i * n + j]; }
};
