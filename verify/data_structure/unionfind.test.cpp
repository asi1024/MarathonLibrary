#define PROBLEM "https://judge.yosupo.jp/problem/unionfind"

#include "snippets/data_structure/rollback_union_find.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  RollbackUnionFind uf(n);
  for (int i = 0; i < q; i++) {
    int t, u, v;
    in >> t >> u >> v;
    if (t == 0) {
      uf.Unite(u, v);
    } else {
      out << uf.Same(u, v) << '\n';
    }
  }
}
