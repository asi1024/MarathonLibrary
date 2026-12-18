#define PROBLEM "https://judge.yosupo.jp/problem/static_range_frequency"

#include <algorithm>
#include <cstdint>
#include <vector>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  // a << 32 | i, sorted. The occurrences of x in [l, r) are the keys in
  // [x << 32 | l, x << 32 | r).
  std::vector<uint64_t> keys(n);
  for (int i = 0; i < n; i++) {
    uint64_t a;
    in >> a;
    keys[i] = a << 32 | i;
  }
  std::sort(keys.begin(), keys.end());
  for (int i = 0; i < q; i++) {
    uint64_t l, r, x;
    in >> l >> r >> x;
    auto lower = std::lower_bound(keys.begin(), keys.end(), x << 32 | l);
    auto upper = std::lower_bound(lower, keys.end(), x << 32 | r);
    out << upper - lower << '\n';
  }
}
