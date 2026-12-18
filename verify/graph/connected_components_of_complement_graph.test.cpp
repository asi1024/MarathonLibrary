#define PROBLEM "https://judge.yosupo.jp/problem/connected_components_of_complement_graph"

#include <utility>
#include <vector>

#include "snippets/graph/complement_components.h"
#include "snippets/graph/csr_graph.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::pair<int, int>> edges;
  for (int i = 0; i < m; i++) {
    int a, b;
    in >> a >> b;
    edges.push_back({a, b});
    edges.push_back({b, a});
  }
  const auto groups = ComplementComponents(CsrGraph<>(n, edges));
  out << groups.size() << '\n';
  for (const auto& group : groups) {
    out << group.size();
    for (const int v : group) out << ' ' << v;
    out << '\n';
  }
}
