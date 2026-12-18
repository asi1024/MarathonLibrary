#define PROBLEM "https://judge.yosupo.jp/problem/biconnected_components"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/lowlink.h"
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
  const auto groups = Lowlink(CsrGraph<int>(n, edges)).BiconnectedComponents();
  out << int(groups.size()) << '\n';
  for (const auto& group : groups) {
    out << int(group.size());
    for (const int v : group) out << ' ' << v;
    out << '\n';
  }
}
