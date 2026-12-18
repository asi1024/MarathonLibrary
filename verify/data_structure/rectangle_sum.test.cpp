#define PROBLEM "https://judge.yosupo.jp/problem/rectangle_sum"

#include <algorithm>
#include <array>
#include <vector>

#include "snippets/data_structure/wavelet_matrix.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<std::array<int, 3>> points(n);
  for (auto& [x, y, w] : points) in >> x >> y >> w;
  std::sort(points.begin(), points.end());
  std::vector<int> xs(n), ys(n), ranks(n);
  std::vector<long long> weights(n);
  for (int i = 0; i < n; i++) {
    xs[i] = points[i][0];
    ys[i] = points[i][1];
    weights[i] = points[i][2];
  }
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  for (int i = 0; i < n; i++) {
    ranks[i] = std::lower_bound(ys.begin(), ys.end(), points[i][1]) - ys.begin();
  }
  WaveletMatrix<long long> wm(ranks, weights);
  for (int i = 0; i < q; i++) {
    int l, d, r, u;
    in >> l >> d >> r >> u;
    const int xl = std::lower_bound(xs.begin(), xs.end(), l) - xs.begin();
    const int xr = std::lower_bound(xs.begin(), xs.end(), r) - xs.begin();
    const int yd = std::lower_bound(ys.begin(), ys.end(), d) - ys.begin();
    const int yu = std::lower_bound(ys.begin(), ys.end(), u) - ys.begin();
    out << wm.RangeFreq(xl, xr, yu).second - wm.RangeFreq(xl, xr, yd).second << '\n';
  }
}
