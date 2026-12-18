#define PROBLEM "https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum"

#include <cstdint>
#include <vector>

#include "snippets/data_structure/segment_tree_beats.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int64_t> a(n);
  for (int i = 0; i < n; i++) in >> a[i];
  SegmentTreeBeats tree(a);
  for (int i = 0; i < q; i++) {
    int t, l, r;
    in >> t >> l >> r;
    if (t == 3) {
      out << tree.Sum(l, r) << '\n';
      continue;
    }
    int64_t b;
    in >> b;
    if (t == 0) {
      tree.Chmin(l, r, b);
    } else if (t == 1) {
      tree.Chmax(l, r, b);
    } else {
      tree.Add(l, r, b);
    }
  }
}
