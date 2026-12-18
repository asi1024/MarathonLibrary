#define PROBLEM "https://judge.yosupo.jp/problem/eulerian_trail_undirected"

#include <utility>
#include <vector>

#include "snippets/graph/eulerian_trail.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    int n, m;
    in >> n >> m;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) in >> u >> v;
    const auto [vertices, trail] = EulerianTrail<false>(n, edges);
    if (vertices.empty()) {
      out << "No\n";
      continue;
    }
    out << "Yes\n";
    for (const int v : vertices) out << v << ' ';
    out << '\n';
    for (const int e : trail) out << e << ' ';
    out << '\n';
  }
}
