#define PROBLEM "https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum"

#include <atcoder/fenwicktree>
#include <atcoder/modint>

#include <algorithm>
#include <utility>
#include <vector>

#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> d(n), u(n), ys(2 * n);
  std::vector<mint> w(n);
  // {x, i} for the left side of rectangle i, {x, ~i} for the right side.
  std::vector<std::pair<int, int>> adds(2 * n);
  for (int i = 0; i < n; i++) {
    int l, r, weight;
    in >> l >> d[i] >> r >> u[i] >> weight;
    w[i] = weight;
    ys[2 * i] = d[i];
    ys[2 * i + 1] = u[i];
    adds[2 * i] = {l, i};
    adds[2 * i + 1] = {r, ~i};
  }
  std::vector<int> qd(q), qu(q);
  // {x, ~i} for the left side of query i, {x, i} for the right side.
  std::vector<std::pair<int, int>> sums(2 * q);
  for (int i = 0; i < q; i++) {
    int l, r;
    in >> l >> qd[i] >> r >> qu[i];
    sums[2 * i] = {l, ~i};
    sums[2 * i + 1] = {r, i};
  }
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  std::sort(adds.begin(), adds.end());
  std::sort(sums.begin(), sums.end());
  auto index = [&](int y) { return std::lower_bound(ys.begin(), ys.end(), y) - ys.begin(); };

  // A corner (x0, y0, c) adds c to every point at (x0, y0) or above and to the right, so
  // c (x - x0) (y - y0) to the sum over [0, x) x [0, y). The trees sum c, c y0, c x0 and
  // c x0 y0 over the corners added so far, by y0.
  std::vector<atcoder::fenwick_tree<mint>> fenwick(4, atcoder::fenwick_tree<mint>(ys.size()));
  auto add_corner = [&](int x0, int y0, mint c) {
    const int j = index(y0);
    fenwick[0].add(j, c);
    fenwick[1].add(j, c * y0);
    fenwick[2].add(j, c * x0);
    fenwick[3].add(j, c * x0 * y0);
  };
  auto prefix_sum = [&](int x, int y) {
    const int j = index(y);
    const mint mx = x, my = y;
    return mx * my * fenwick[0].sum(0, j) - mx * fenwick[1].sum(0, j) -
           my * fenwick[2].sum(0, j) + fenwick[3].sum(0, j);
  };

  std::vector<mint> answer(q);
  int k = 0;
  for (auto [x, i] : sums) {
    for (; k < 2 * n && adds[k].first < x; k++) {
      const auto [x0, j] = adds[k];
      const int r = j >= 0 ? j : ~j;
      const mint c = j >= 0 ? w[r] : -w[r];
      add_corner(x0, d[r], c);
      add_corner(x0, u[r], -c);
    }
    const int r = i >= 0 ? i : ~i;
    const mint s = prefix_sum(x, qu[r]) - prefix_sum(x, qd[r]);
    answer[r] += i >= 0 ? s : -s;
  }
  for (int i = 0; i < q; i++) out << answer[i].val() << '\n';
}
