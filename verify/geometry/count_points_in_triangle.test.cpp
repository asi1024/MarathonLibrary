#define PROBLEM "https://judge.yosupo.jp/problem/count_points_in_triangle"

#include <utility>
#include <vector>

#include "snippets/geometry/points_in_triangle.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m, q;
  in >> n;
  std::vector<std::pair<long long, long long>> a(n);
  for (auto& [x, y] : a) in >> x >> y;
  in >> m;
  std::vector<std::pair<long long, long long>> b(m);
  for (auto& [x, y] : b) in >> x >> y;
  const PointsInTriangle pit(a, b);
  in >> q;
  while (q--) {
    int i, j, k;
    in >> i >> j >> k;
    out << pit.Count(i, j, k) << '\n';
  }
}
