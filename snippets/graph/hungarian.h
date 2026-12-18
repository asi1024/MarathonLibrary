#pragma once

#include <algorithm>
#include <cassert>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>


// Minimum-cost assignment of the n rows of an n x m cost matrix (n <= m: transpose it if there are
// more rows than columns) to distinct columns, by the Hungarian method with potentials in
// O(n^2 m). Returns {cost, p}: row i gets column p[i]. The cost and the potentials are in
// std::common_type_t<T, long long>, long long for int.
template <class T>
std::pair<std::common_type_t<T, long long>, std::vector<int>> Hungarian(
    const std::vector<std::vector<T>>& a) {
  using Sum = std::common_type_t<T, long long>;
  if (a.empty()) return {0, {}};
  const int n = a.size(), m = a[0].size();
  assert(n <= m);
  const Sum INF = std::numeric_limits<Sum>::max();
  std::vector<Sum> u(n), v(m + 1), min_v(m + 1);
  std::vector<int> p(m + 1, -1), way(m + 1);  // p[j]: the row of column j; column m is virtual
  std::vector<char> used(m + 1);
  for (int i = 0; i < n; i++) {
    // Dijkstra on reduced costs from row i until it reaches a free column.
    p[m] = i;
    int j0 = m;
    std::fill(min_v.begin(), min_v.end(), INF);
    std::fill(used.begin(), used.end(), false);
    while (p[j0] != -1) {
      used[j0] = true;
      const int i0 = p[j0];
      Sum delta = INF;
      int j1 = 0;
      for (int j = 0; j < m; j++) {
        if (used[j]) continue;
        const Sum cur = a[i0][j] - u[i0] - v[j];
        if (cur < min_v[j]) min_v[j] = cur, way[j] = j0;
        if (min_v[j] < delta) delta = min_v[j], j1 = j;
      }
      for (int j = 0; j <= m; j++) {
        if (used[j]) {
          u[p[j]] += delta;
          v[j] -= delta;
        } else {
          min_v[j] -= delta;
        }
      }
      j0 = j1;
    }
    for (; j0 != m; j0 = way[j0]) p[j0] = p[way[j0]];
  }
  std::vector<int> col(n);
  Sum cost = 0;
  for (int j = 0; j < m; j++) {
    if (p[j] != -1) col[p[j]] = j, cost += a[p[j]][j];
  }
  return {cost, col};
}
