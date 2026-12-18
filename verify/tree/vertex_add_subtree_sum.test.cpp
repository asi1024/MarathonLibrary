#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_subtree_sum"

#include <atcoder/fenwicktree>

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/heavy_light_decomposition.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> a(n);
  for (int& x : a) in >> x;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(2 * (n - 1));
  for (int v = 1; v < n; v++) {
    int p;
    in >> p;
    edges.push_back({p, v});
    edges.push_back({v, p});
  }
  const HeavyLightDecomposition hld(CsrGraph<int>(n, edges), 0);
  atcoder::fenwick_tree<long long> fenwick(n);
  for (int v = 0; v < n; v++) fenwick.add(hld.in[v], a[v]);
  for (int i = 0; i < q; i++) {
    int t, u;
    in >> t >> u;
    if (t == 0) {
      int x;
      in >> x;
      fenwick.add(hld.in[u], x);
    } else {
      out << fenwick.sum(hld.in[u], hld.out[u]) << '\n';
    }
  }
}
