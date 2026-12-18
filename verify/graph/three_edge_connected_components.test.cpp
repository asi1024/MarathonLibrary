#define PROBLEM "https://judge.yosupo.jp/problem/three_edge_connected_components"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/three_edge_connected_components.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::pair<int, int>> edges(2 * m);
  for (int i = 0; i < m; i++) {
    int a, b;
    in >> a >> b;
    edges[2 * i] = {a, b};
    edges[2 * i + 1] = {b, a};
  }
  const auto [count, ids] = ThreeEdgeConnectedComponents(CsrGraph<int>(n, edges));
  std::vector<std::pair<int, int>> members(n);
  for (int v = 0; v < n; v++) members[v] = {ids[v], v};
  const CsrGraph<int> groups(count, members);
  out << count << '\n';
  for (int i = 0; i < count; i++) {
    out << int(groups[i].size());
    for (const int v : groups[i]) out << ' ' << v;
    out << '\n';
  }
}
