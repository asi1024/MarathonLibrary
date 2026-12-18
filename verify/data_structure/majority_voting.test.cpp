#define PROBLEM "https://judge.yosupo.jp/problem/majority_voting"

#include <atcoder/fenwicktree>
#include <atcoder/segtree>

#include <algorithm>
#include <cstdint>
#include <vector>

#include "verify/common/fast_io.h"

// Boyer-Moore majority vote: the only value that can be the majority, and how
// many votes it has left.
struct S {
  int value, count;
};

S op(S x, S y) {
  if (x.value == y.value) return {x.value, x.count + y.count};
  return x.count >= y.count ? S{x.value, x.count - y.count} : S{y.value, y.count - x.count};
}
S e() { return {-1, 0}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> a(n);
  for (int i = 0; i < n; i++) in >> a[i];
  std::vector<int> t(q), x(q), y(q);
  for (int i = 0; i < q; i++) in >> t[i] >> x[i] >> y[i];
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
  std::vector<S> votes(n);
  for (int i = 0; i < n; i++) {
    fenwick.add(index(a[i], i), 1);
    votes[i] = {a[i], 1};
  }
  atcoder::segtree<S, op, e> seg(votes);
  for (int i = 0; i < q; i++) {
    if (t[i] == 0) {
      const int p = x[i];
      fenwick.add(index(a[p], p), -1);
      a[p] = y[i];
      fenwick.add(index(a[p], p), 1);
      seg.set(p, {a[p], 1});
    } else {
      const int l = x[i], r = y[i];
      const int v = seg.prod(l, r).value;
      const bool majority = v >= 0 && 2 * fenwick.sum(index(v, l), index(v, r)) > r - l;
      out << (majority ? v : -1) << '\n';
    }
  }
}
