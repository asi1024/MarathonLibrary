#define PROBLEM "https://judge.yosupo.jp/problem/cycle_detection_undirected"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/cycle_detection.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::pair<int, std::pair<int, int>>> edges;
  for (int i = 0; i < m; i++) {
    int u, v;
    in >> u >> v;
    edges.push_back({u, {v, i}});
    edges.push_back({v, {u, i}});
  }
  const auto [vertices, cycle] = FindCycle(CsrGraph<std::pair<int, int>>(n, edges));
  if (cycle.empty()) {
    out << -1 << '\n';
    return 0;
  }
  out << cycle.size() << '\n';
  for (const int v : vertices) out << v << ' ';
  out << '\n';
  for (const int e : cycle) out << e << ' ';
  out << '\n';
}
