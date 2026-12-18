#define PROBLEM "https://judge.yosupo.jp/problem/range_linear_add_range_min"

#include "snippets/data_structure/range_linear_add_range_min.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> a(n);
  for (long long& x : a) in >> x;
  RangeLinearAddRangeMin seg(a);
  for (int i = 0; i < q; i++) {
    int t, l, r;
    in >> t >> l >> r;
    if (t == 0) {
      long long b, c;
      in >> b >> c;
      seg.Add(l, r, b, c);
    } else {
      out << seg.Min(l, r) << '\n';
    }
  }
}
