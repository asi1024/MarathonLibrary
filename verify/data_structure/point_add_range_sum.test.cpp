#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"

#include <atcoder/fenwicktree>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  atcoder::fenwick_tree<long long> fenwick(n);
  for (int i = 0; i < n; i++) {
    int a;
    in >> a;
    fenwick.add(i, a);
  }
  for (int i = 0; i < q; i++) {
    int t, a, b;
    in >> t >> a >> b;
    if (t == 0) {
      fenwick.add(a, b);
    } else {
      out << fenwick.sum(a, b) << '\n';
    }
  }
}
