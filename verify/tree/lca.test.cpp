#define PROBLEM "https://judge.yosupo.jp/problem/lca"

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
  std::vector<std::pair<int, int>> edges;
  edges.reserve(2 * (n - 1));
  for (int v = 1; v < n; v++) {
    int p;
    in >> p;
    edges.push_back({p, v});
    edges.push_back({v, p});
  }
  const HeavyLightDecomposition hld(CsrGraph<int>(n, edges), 0);
  for (int i = 0; i < q; i++) {
    int u, v;
    in >> u >> v;
    out << hld.Lca(u, v) << '\n';
  }
}
