#define PROBLEM "https://judge.yosupo.jp/problem/jump_on_tree"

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
  std::vector<std::pair<int, int>> edges(2 * (n - 1));
  for (int i = 0; i < n - 1; i++) {
    int a, b;
    in >> a >> b;
    edges[2 * i] = {a, b};
    edges[2 * i + 1] = {b, a};
  }
  const HeavyLightDecomposition hld(CsrGraph<int>(n, edges), 0);
  for (int i = 0; i < q; i++) {
    int s, t, k;
    in >> s >> t >> k;
    out << hld.Jump(s, t, k) << '\n';
  }
}
