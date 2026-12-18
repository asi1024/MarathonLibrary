#define PROBLEM "https://judge.yosupo.jp/problem/bipartitematching"

#include <utility>
#include <vector>

#include "snippets/graph/bipartite_matching.h"
#include "snippets/graph/csr_graph.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int l, r, m;
  in >> l >> r >> m;
  std::vector<std::pair<int, int>> edges(m);
  for (auto& [a, b] : edges) in >> a >> b;
  const BipartiteMatching matching(CsrGraph<int>(l, edges), r);
  out << matching.size << '\n';
  for (int i = 0; i < l; i++) {
    if (matching.left[i] != -1) out << i << ' ' << matching.left[i] << '\n';
  }
}
