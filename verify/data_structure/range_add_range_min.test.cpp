#define PROBLEM "https://judge.yosupo.jp/problem/range_add_range_min"

#include <atcoder/lazysegtree>

#include <algorithm>
#include <limits>
#include <vector>

#include "verify/common/fast_io.h"

long long op(long long x, long long y) { return std::min(x, y); }
long long e() { return std::numeric_limits<long long>::max(); }
long long mapping(long long f, long long x) { return x + f; }
long long composition(long long f, long long g) { return f + g; }
long long id() { return 0; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> a(n);
  for (int i = 0; i < n; i++) in >> a[i];
  // Only nodes inside [0, n) are mapped, so e() never overflows.
  atcoder::lazy_segtree<long long, op, e, long long, mapping, composition, id> seg(a);
  for (int i = 0; i < q; i++) {
    int t, l, r;
    in >> t >> l >> r;
    if (t == 0) {
      int x;
      in >> x;
      seg.apply(l, r, x);
    } else {
      out << seg.prod(l, r) << '\n';
    }
  }
}
