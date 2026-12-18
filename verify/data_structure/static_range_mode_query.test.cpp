#define PROBLEM "https://judge.yosupo.jp/problem/static_range_mode_query"

#include <algorithm>
#include <vector>

#include "snippets/data_structure/static_range_mode.h"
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
  StaticRangeMode mode(a);
  for (int i = 0; i < q; i++) {
    int l, r;
    in >> l >> r;
    const auto [x, count] = mode.Mode(l, r);
    out << values[x] << ' ' << count << '\n';
  }
}
