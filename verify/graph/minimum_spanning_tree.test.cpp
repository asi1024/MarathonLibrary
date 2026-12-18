#define PROBLEM "https://judge.yosupo.jp/problem/minimum_spanning_tree"

#include <atcoder/dsu>

#include <algorithm>
#include <numeric>
#include <vector>

#include "verify/common/fast_io.h"

// Kruskal's algorithm.
int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<int> a(m), b(m), c(m), order(m);
  for (int i = 0; i < m; i++) in >> a[i] >> b[i] >> c[i];
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(), [&](int i, int j) { return c[i] < c[j]; });
  atcoder::dsu uf(n);
  long long total = 0;
  std::vector<int> tree;
  for (const int i : order) {
    if (uf.same(a[i], b[i])) continue;
    uf.merge(a[i], b[i]);
    total += c[i];
    tree.push_back(i);
  }
  out << total << '\n';
  for (int i = 0; i < n - 1; i++) out << tree[i] << (i + 2 < n ? ' ' : '\n');
}
