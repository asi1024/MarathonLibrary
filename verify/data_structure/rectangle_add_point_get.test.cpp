#define PROBLEM "https://judge.yosupo.jp/problem/rectangle_add_point_get"

#include <utility>
#include <vector>

#include "snippets/data_structure/fenwick_tree_2d.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  // Query i: a rectangle [l, r) x [d, u) with weight w if type 0, a point (l, d) otherwise.
  std::vector<int> type(n + q, 0), l(n + q), d(n + q), r(n + q), u(n + q), w(n + q);
  std::vector<std::pair<int, int>> points;
  for (int i = 0; i < n + q; i++) {
    if (i >= n) in >> type[i];
    in >> l[i] >> d[i];
    if (type[i] == 0) {
      in >> r[i] >> u[i] >> w[i];
    } else {
      points.push_back({l[i], d[i]});
    }
  }
  FenwickTree2D<long long> tree(points);
  for (int i = 0; i < n + q; i++) {
    if (type[i] == 0) {
      tree.Add(l[i], d[i], r[i], u[i], w[i]);
    } else {
      out << tree.Get(l[i], d[i]) << '\n';
    }
  }
}
