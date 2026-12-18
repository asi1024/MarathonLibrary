#define PROBLEM "https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound"

#include <algorithm>
#include <utility>
#include <vector>

#include "snippets/data_structure/wavelet_matrix.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> a(n);
  for (int i = 0; i < n; i++) in >> a[i];
  std::vector<int> values = a;
  std::sort(values.begin(), values.end());
  values.erase(std::unique(values.begin(), values.end()), values.end());
  std::vector<int> ranks(n);
  for (int i = 0; i < n; i++) {
    ranks[i] = std::lower_bound(values.begin(), values.end(), a[i]) - values.begin();
  }
  WaveletMatrix<long long> wm(std::move(ranks), std::vector<long long>(a.begin(), a.end()));
  for (int i = 0; i < q; i++) {
    int l, r, x;
    in >> l >> r >> x;
    const int upper = std::upper_bound(values.begin(), values.end(), x) - values.begin();
    const auto [count, sum] = wm.RangeFreq(l, r, upper);
    out << count << ' ' << sum << '\n';
  }
}
