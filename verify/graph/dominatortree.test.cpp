#define PROBLEM "https://judge.yosupo.jp/problem/dominatortree"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/dominator_tree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m, s;
  in >> n >> m >> s;
  std::vector<std::pair<int, int>> edges(m);
  for (auto& [a, b] : edges) in >> a >> b;
  const std::vector<int> idom = DominatorTree(CsrGraph<int>(n, edges), s);
  for (int v = 0; v < n; v++) out << idom[v] << (v + 1 < n ? ' ' : '\n');
}
