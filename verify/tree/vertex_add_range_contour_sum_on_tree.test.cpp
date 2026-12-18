#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree"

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
  for (int v = 0; v < n; v++) tree.Add(v, a[v]);
  for (int i = 0; i < q; i++) {
    int t, p;
    in >> t >> p;
    if (t == 0) {
      long long x;
      in >> x;
      tree.Add(p, x);
    } else {
      int l, r;
      in >> l >> r;
      out << tree.Sum(p, l, r) << '\n';
    }
  }
}
