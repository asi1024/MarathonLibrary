#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum"

#include <vector>

#include "snippets/tree/link_cut_tree.h"
#include "verify/common/fast_io.h"

long long Add(long long a, long long b) { return a + b; }
long long Zero() { return 0; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> a(n);
  for (auto& x : a) in >> x;
  LinkCutTree<long long, Add, Zero> lct(a);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    in >> u >> v;
    lct.Link(u, v);
  }
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t == 0) {
      int u, v, w, x;
      in >> u >> v >> w >> x;
      lct.Cut(u, v);
      lct.Link(w, x);
    } else if (t == 1) {
      int p;
      long long x;
      in >> p >> x;
      lct.Set(p, lct.Get(p) + x);
    } else {
      int u, v;
      in >> u >> v;
      out << lct.Prod(u, v) << '\n';
    }
  }
}
