#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"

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
  for (int i = 0; i < n; i++) {
    a[i] = std::lower_bound(values.begin(), values.end(), a[i]) - values.begin();
  }
  WaveletMatrix wm(std::move(a));
  for (int i = 0; i < q; i++) {
    int l, r, k;
    in >> l >> r >> k;
    out << values[wm.Kth(l, r, k)] << '\n';
  }
}
