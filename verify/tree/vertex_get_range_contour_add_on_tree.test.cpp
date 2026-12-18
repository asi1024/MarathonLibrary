#define PROBLEM "https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/contour_fenwick_tree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> a(n);
  for (auto& x : a) in >> x;
  std::vector<std::pair<int, int>> edges;
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    in >> u >> v;
    edges.push_back({u, v});
    edges.push_back({v, u});
  }
  ContourFenwickTree<long long> tree(CsrGraph<int>(n, edges));
  for (int i = 0; i < q; i++) {
    int t, p;
    in >> t >> p;
    if (t == 0) {
      int l, r;
      long long x;
      in >> l >> r >> x;
      tree.Add(p, l, r, x);
    } else {
      out << a[p] + tree.Get(p) << '\n';
    }
  }
}
