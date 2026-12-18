#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/dijkstra.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m, s, t;
  in >> n >> m >> s >> t;
  std::vector<std::pair<int, std::pair<int, int>>> edges(m);
  for (auto& [a, e] : edges) in >> a >> e.first >> e.second;
  const auto [dist, parent] = Dijkstra(CsrGraph<std::pair<int, int>>(n, edges), s);
  if (dist[t] < 0) {
    out << -1 << '\n';
    return 0;
  }
  std::vector<int> path = {t};
  while (path.back() != s) path.push_back(parent[path.back()]);
  out << dist[t] << ' ' << int(path.size()) - 1 << '\n';
  for (int i = path.size() - 1; i > 0; i--) out << path[i] << ' ' << path[i - 1] << '\n';
}
