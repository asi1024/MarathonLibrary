#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_frequency"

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
  std::vector<int> a(n);
  for (int i = 0; i < n; i++) in >> a[i];
  std::vector<int> t(q), x(q), y(q), z(q);
  for (int i = 0; i < q; i++) {
    in >> t[i] >> x[i] >> y[i];
    if (t[i] == 1) in >> z[i];
  }
  // Every value v that each position i ever has, ordered by v and then by i. The
  // occurrences of v in [l, r) are the keys in [key(v, l), key(v, r)) that are present.
  auto key = [](uint64_t v, int i) { return v << 32 | i; };
  std::vector<uint64_t> keys;
  for (int i = 0; i < n; i++) keys.push_back(key(a[i], i));
  for (int i = 0; i < q; i++) {
    if (t[i] == 0) keys.push_back(key(y[i], x[i]));
  }
  std::sort(keys.begin(), keys.end());
  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
  auto index = [&](int v, int i) {
    return std::lower_bound(keys.begin(), keys.end(), key(v, i)) - keys.begin();
  };
  atcoder::fenwick_tree<int> fenwick(keys.size());
  for (int i = 0; i < n; i++) fenwick.add(index(a[i], i), 1);
  for (int i = 0; i < q; i++) {
    if (t[i] == 0) {
      const int k = x[i];
      fenwick.add(index(a[k], k), -1);
      a[k] = y[i];
      fenwick.add(index(a[k], k), 1);
    } else {
      out << fenwick.sum(index(z[i], x[i]), index(z[i], y[i])) << '\n';
    }
  }
}
