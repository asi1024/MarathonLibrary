#pragma once

#include <algorithm>
#include <climits>
#include <tuple>
#include <utility>
#include <vector>


// At most 4n edges {w, i, j}, w = |x_i - x_j| + |y_i - y_j|, that contain a minimum spanning tree
// of the points p under the Manhattan distance, in O(n log n): each point is joined to a nearest
// one in each octant of its right half-plane, and of any two points one lies in the right
// half-plane of the other. Exact for |x|, |y| <= 1e18.
inline std::vector<std::tuple<long long, int, int>> ManhattanMstEdges(
    const std::vector<std::pair<long long, long long>>& p) {
  const int n = p.size();
  // The points in increasing order of a x + b y, ties by index: as if point i moved by epsilon
  // (i, 2i), which leaves no ties in x, y, y - x or x + y, and the reversed order is that of the
  // negation.
  auto sorted = [&](int a, int b) {
    std::vector<std::pair<long long, int>> key(n);
    for (int i = 0; i < n; i++) key[i] = {a * p[i].first + b * p[i].second, i};
    std::sort(key.begin(), key.end());
    std::vector<int> order(n);
    for (int k = 0; k < n; k++) order[k] = key[k].second;
    return order;
  };
  auto reversed = [](std::vector<int> order) {
    std::reverse(order.begin(), order.end());
    return order;
  };
  std::vector<std::tuple<long long, int, int>> edges;
  edges.reserve(4 * n);
  // A Fenwick tree of prefix minima: least[r] is the least h over its range, that of point at[r].
  std::vector<int> rank(n), at(n + 1);
  std::vector<long long> least(n + 1);
  // The octant of i is the j after it in both orders f and g, and there the distance is
  // h_j - h_i for h = x + sign * y. Sweep f from the back, with the minima of h over the ranks in
  // g from the back.
  auto sweep = [&](const std::vector<int>& f, const std::vector<int>& g, long long sign) {
    for (int k = 0; k < n; k++) rank[g[n - 1 - k]] = k + 1;
    std::fill(least.begin(), least.end(), LLONG_MAX);
    for (int k = n - 1; k >= 0; k--) {
      const int i = f[k];
      const long long h = p[i].first + sign * p[i].second;
      long long h_j = LLONG_MAX;
      int j = -1;
      for (int r = rank[i] - 1; r > 0; r &= r - 1) {
        if (least[r] < h_j) h_j = least[r], j = at[r];
      }
      if (j >= 0) edges.push_back({h_j - h, i, j});
      // The ranges further up contain this one, so they hold at most least[r] already.
      for (int r = rank[i]; r <= n && h < least[r]; r += r & -r) least[r] = h, at[r] = i;
    }
  };
  const std::vector<int> by_x = sorted(1, 0), by_y = sorted(0, 1);
  const std::vector<int> by_diff = sorted(-1, 1), by_sum = sorted(1, 1);
  sweep(by_x, by_diff, 1);              // 45 to 90 degrees: x and y - x increase
  sweep(by_y, reversed(by_diff), 1);    // 0 to 45: y and x - y increase
  sweep(reversed(by_y), by_sum, -1);    // -45 to 0: -y and x + y increase
  sweep(by_x, reversed(by_sum), -1);    // -90 to -45: x and -x - y increase
  return edges;
}
