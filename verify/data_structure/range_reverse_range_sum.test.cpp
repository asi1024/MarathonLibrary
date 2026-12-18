#define PROBLEM "https://judge.yosupo.jp/problem/range_reverse_range_sum"

#include <cstdint>
#include <vector>

#include "snippets/data_structure/implicit_treap.h"
#include "verify/common/fast_io.h"

int64_t op(int64_t a, int64_t b) { return a + b; }
int64_t e() { return 0; }

struct F {};

int64_t mapping(F, int64_t x) { return x; }
F composition(F, F) { return {}; }
F id() { return {}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int64_t> a(n);
  for (int i = 0; i < n; i++) in >> a[i];
  ImplicitTreap<int64_t, op, e, F, mapping, composition, id> treap(a);
  for (int i = 0; i < q; i++) {
    int t, l, r;
    in >> t >> l >> r;
    if (t == 0) {
      treap.Reverse(l, r);
    } else {
      out << treap.Prod(l, r) << '\n';
    }
  }
}
