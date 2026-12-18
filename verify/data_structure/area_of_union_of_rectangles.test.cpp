#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"

#include <atcoder/lazysegtree>

#include <algorithm>
#include <limits>
#include <utility>
#include <vector>

#include "verify/common/fast_io.h"

// The minimum cover count of the y-blocks, and their total length at it.
struct S {
  int min, len;
};

S op(S x, S y) {
  if (x.min != y.min) return x.min < y.min ? x : y;
  return {x.min, x.len + y.len};
}
S e() { return {std::numeric_limits<int>::max(), 0}; }
S mapping(int f, S x) { return {x.min + f, x.len}; }
int composition(int f, int g) { return f + g; }
int id() { return 0; }

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<int> d(n), u(n), ys(2 * n);
  // {x, i} for the left side of rectangle i, {x, ~i} for the right side.
  std::vector<std::pair<int, int>> events(2 * n);
  for (int i = 0; i < n; i++) {
    int l, r;
    in >> l >> d[i] >> r >> u[i];
    ys[2 * i] = d[i];
    ys[2 * i + 1] = u[i];
    events[2 * i] = {l, i};
    events[2 * i + 1] = {r, ~i};
  }
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  auto index = [&](int y) { return std::lower_bound(ys.begin(), ys.end(), y) - ys.begin(); };
  for (int i = 0; i < n; i++) {
    d[i] = index(d[i]);
    u[i] = index(u[i]);
  }
  std::sort(events.begin(), events.end());
  // Block i is [ys[i], ys[i + 1]).
  std::vector<S> blocks(ys.size() - 1);
  for (int i = 0; i + 1 < (int)ys.size(); i++) blocks[i] = {0, ys[i + 1] - ys[i]};
  atcoder::lazy_segtree<S, op, e, int, mapping, composition, id> seg(blocks);
  const int total = ys.back() - ys.front();
  long long area = 0;
  for (int k = 0; k < 2 * n; k++) {
    auto [x, i] = events[k];
    if (k > 0) {
      const S s = seg.all_prod();
      area += (long long)(total - (s.min == 0 ? s.len : 0)) * (x - events[k - 1].first);
    }
    if (i >= 0) {
      seg.apply(d[i], u[i], 1);
    } else {
      seg.apply(d[~i], u[~i], -1);
    }
  }
  out << area << '\n';
}
