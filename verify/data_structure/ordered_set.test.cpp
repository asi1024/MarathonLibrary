#define PROBLEM "https://judge.yosupo.jp/problem/ordered_set"

#include <atcoder/segtree>

#include <algorithm>
#include <vector>

#include "verify/common/fast_io.h"

int op(int x, int y) { return x + y; }
int e() { return 0; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> a(n), t(q), x(q);
  for (int i = 0; i < n; i++) in >> a[i];
  for (int i = 0; i < q; i++) in >> t[i] >> x[i];
  // Leaf i counts whether xs[i] is in the set; nothing else can be.
  std::vector<int> xs = a;
  for (int i = 0; i < q; i++) {
    if (t[i] == 0) xs.push_back(x[i]);
  }
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  const int m = xs.size();
  std::vector<int> present(m);
  for (int i = 0, j = 0; i < n; i++) {
    while (xs[j] < a[i]) j++;
    present[j] = 1;
  }
  atcoder::segtree<int, op, e> seg(present);
  auto value = [&](int i) { return i < m ? xs[i] : -1; };
  for (int i = 0; i < q; i++) {
    // [0, lower) are the values below x, and [0, upper) those up to x.
    const int lower = std::lower_bound(xs.begin(), xs.end(), x[i]) - xs.begin();
    const int upper = lower + (lower < m && xs[lower] == x[i]);
    if (t[i] == 0) {
      seg.set(lower, 1);
    } else if (t[i] == 1) {
      if (upper > lower) seg.set(lower, 0);
    } else if (t[i] == 2) {
      out << value(seg.max_right(0, [&](int s) { return s < x[i]; })) << '\n';
    } else if (t[i] == 3) {
      out << seg.prod(0, upper) << '\n';
    } else if (t[i] == 4) {
      const int j = seg.min_left(upper, [](int s) { return s == 0; });
      out << (j > 0 ? xs[j - 1] : -1) << '\n';
    } else {
      out << value(seg.max_right(lower, [](int s) { return s == 0; })) << '\n';
    }
  }
}
