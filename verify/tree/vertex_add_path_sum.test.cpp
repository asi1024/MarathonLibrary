#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_path_sum"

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
  std::vector<std::pair<int, int>> edges(2 * (n - 1));
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    in >> u >> v;
    edges[2 * i] = {u, v};
    edges[2 * i + 1] = {v, u};
  }
  const HeavyLightDecomposition hld(CsrGraph<int>(n, edges), 0);
  atcoder::fenwick_tree<long long> fenwick(n);
  for (int v = 0; v < n; v++) fenwick.add(hld.in[v], a[v]);
  for (int i = 0; i < q; i++) {
    int t, u, v;
    in >> t >> u >> v;
    if (t == 0) {
      fenwick.add(hld.in[u], v);
    } else {
      long long sum = 0;
      hld.Path(u, v, [&](int l, int r, bool) { sum += fenwick.sum(l, r); });
      out << sum << '\n';
    }
  }
}
