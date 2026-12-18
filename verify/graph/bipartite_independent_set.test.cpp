#define PROBLEM "https://judge.yosupo.jp/problem/bipartite_independent_set"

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
  const auto [left, right] = matching.MaximumIndependentSet();
  out << int(left.size() + right.size()) << '\n';
  for (const int i : left) out << i << ' ';
  for (const int i : right) out << l + i << ' ';
  out << '\n';
}
