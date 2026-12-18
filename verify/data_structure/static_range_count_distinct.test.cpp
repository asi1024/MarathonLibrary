#define PROBLEM "https://judge.yosupo.jp/problem/static_range_count_distinct"

#include <atcoder/fenwicktree>

#include <algorithm>
#include <cstdint>
#include <vector>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  // a << 32 | i, sorted, to find the previous occurrence of each value.
  std::vector<uint64_t> keys(n);
  for (int i = 0; i < n; i++) {
    uint64_t a;
    in >> a;
    keys[i] = a << 32 | i;
  }
  std::sort(keys.begin(), keys.end());
  std::vector<int> prev(n, -1);
  for (int k = 1; k < n; k++) {
    if (keys[k] >> 32 == keys[k - 1] >> 32) prev[uint32_t(keys[k])] = uint32_t(keys[k - 1]);
  }
  // The queries by r, as linked lists.
  std::vector<int> l(q), head(n + 1, -1), next(q);
  for (int i = 0; i < q; i++) {
    int r;
    in >> l[i] >> r;
    next[i] = head[r];
    head[r] = i;
  }
  // Sweeping r, only the last occurrence of each value in [0, r) counts.
  std::vector<int> answer(q);
  atcoder::fenwick_tree<int> fenwick(n);
  for (int r = 0; r <= n; r++) {
    for (int i = head[r]; i >= 0; i = next[i]) answer[i] = fenwick.sum(l[i], r);
    if (r == n) break;
    fenwick.add(r, 1);
    if (prev[r] >= 0) fenwick.add(prev[r], -1);
  }
  for (int i = 0; i < q; i++) out << answer[i] << '\n';
}
