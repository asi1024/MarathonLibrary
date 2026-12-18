#define PROBLEM "https://judge.yosupo.jp/problem/static_range_sum"

#include <vector>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> prefix(n + 1);
  for (int i = 0; i < n; i++) {
    int a;
    in >> a;
    prefix[i + 1] = prefix[i] + a;
  }
  for (int i = 0; i < q; i++) {
    int l, r;
    in >> l >> r;
    out << prefix[r] - prefix[l] << '\n';
  }
}
