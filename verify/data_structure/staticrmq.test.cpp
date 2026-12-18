#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"

#include <algorithm>
#include <vector>

#include "snippets/data_structure/sparse_table.h"
#include "verify/common/fast_io.h"

int op(int a, int b) { return std::min(a, b); }
int e() { return 1 << 30; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> a(n);
  for (int i = 0; i < n; i++) in >> a[i];
  SparseTable<int, op, e> table(a);
  for (int i = 0; i < q; i++) {
    int l, r;
    in >> l >> r;
    out << table.Prod(l, r) << '\n';
  }
}
