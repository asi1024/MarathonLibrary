#pragma once

#include <algorithm>
#include <utility>
#include <vector>


// The vertices of the convex hull of p as indices into p, counterclockwise from the least (x, y),
// by Andrew's monotone chain in O(n log n). Points inside an edge are left out, and coincident
// points give one index. Exact for |x|, |y| <= 1e9: a cross product is at most 8e18 < 2^63.
inline std::vector<int> ConvexHull(const std::vector<std::pair<long long, long long>>& p) {
  const int n = p.size();
  if (n <= 1) return std::vector<int>(n, 0);  // {} or {0}
  // The points sorted with their indices.
  std::vector<std::pair<std::pair<long long, long long>, int>> s(n);
  for (int i = 0; i < n; i++) s[i] = {p[i], i};
  std::sort(s.begin(), s.end());
  // > 0 iff s[a], s[b], s[c] turn left.
  auto turn = [&](int a, int b, int c) {
    const auto [ax, ay] = s[a].first;
    const auto [bx, by] = s[b].first;
    const auto [cx, cy] = s[c].first;
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
  };
  // The lower chain left to right, then the upper chain back; each point pops the last one off
  // while the last two and it fail to turn strictly left.
  std::vector<int> h(2 * n);
  int k = 0;
  for (int i = 0; i < n; i++) {
    while (k >= 2 && turn(h[k - 2], h[k - 1], i) <= 0) k--;
    h[k++] = i;
  }
  for (int i = n - 2, lower = k + 1; i >= 0; i--) {
    while (k >= lower && turn(h[k - 2], h[k - 1], i) <= 0) k--;
    h[k++] = i;
  }
  h.resize(k - 1);  // h[k - 1] is h[0] again
  if (k == 3 && s[h[0]].first == s[h[1]].first) h.pop_back();  // all the points coincide
  for (int& i : h) i = s[i].second;
  return h;
}
