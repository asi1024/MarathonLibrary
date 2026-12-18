#define PROBLEM "https://judge.yosupo.jp/problem/point_add_rectangle_sum"

#include <utility>
#include <vector>

#include "snippets/data_structure/fenwick_tree_2d.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  // Query i: a point (x, y, w) if type 0, a rectangle [l, r) x [d, u) = (x, y, w, u) otherwise.
  std::vector<int> type(n + q, 0), x(n + q), y(n + q), w(n + q), u(n + q);
  std::vector<std::pair<int, int>> points;
  for (int i = 0; i < n + q; i++) {
    if (i >= n) in >> type[i];
    in >> x[i] >> y[i] >> w[i];
    if (type[i] == 0) {
      points.push_back({x[i], y[i]});
    } else {
      in >> u[i];
    }
  }
  FenwickTree2D<long long> tree(points);
  for (int i = 0; i < n + q; i++) {
    if (type[i] == 0) {
      tree.Add(x[i], y[i], w[i]);
    } else {
      out << tree.Sum(x[i], y[i], w[i], u[i]) << '\n';
    }
  }
}
