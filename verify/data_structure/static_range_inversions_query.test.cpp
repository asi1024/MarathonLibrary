#define PROBLEM "https://judge.yosupo.jp/problem/static_range_inversions_query"

#include <algorithm>
#include <vector>

#include <atcoder/fenwicktree>

#include "snippets/data_structure/mo.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> a(n);
  for (int i = 0; i < n; i++) in >> a[i];
  std::vector<int> values = a;
  std::sort(values.begin(), values.end());
  values.erase(std::unique(values.begin(), values.end()), values.end());
  for (int i = 0; i < n; i++) {
    a[i] = std::lower_bound(values.begin(), values.end(), a[i]) - values.begin();
  }
  Mo mo(n);
  for (int i = 0; i < q; i++) {
    int l, r;
    in >> l >> r;
    mo.AddQuery(l, r);
  }
  atcoder::fenwick_tree<int> fenwick(values.size());
  long long inversions = 0;
  int size = 0;
  std::vector<long long> answers(q);
  mo.Run(
      [&](int i) {
        inversions += fenwick.sum(0, a[i]);
        fenwick.add(a[i], 1);
        size++;
      },
      [&](int i) {
        inversions += size - fenwick.sum(0, a[i] + 1);
        fenwick.add(a[i], 1);
        size++;
      },
      [&](int i) {
        fenwick.add(a[i], -1);
        size--;
        inversions -= fenwick.sum(0, a[i]);
      },
      [&](int i) {
        fenwick.add(a[i], -1);
        size--;
        inversions -= size - fenwick.sum(0, a[i] + 1);
      },
      [&](int j) { answers[j] = inversions; });
  for (int i = 0; i < q; i++) out << answers[i] << '\n';
}
