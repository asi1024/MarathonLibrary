#define PROBLEM "https://judge.yosupo.jp/problem/bipartite_edge_coloring"

#include <utility>
#include <vector>

#include "snippets/graph/bipartite_edge_coloring.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int l, r, m;
  in >> l >> r >> m;
  std::vector<std::pair<int, int>> edges(m);
  for (auto& [a, b] : edges) in >> a >> b;
  const BipartiteEdgeColoring coloring(l, r, edges);
  out << coloring.num_colors << '\n';
  for (const int c : coloring.color) out << c << '\n';
}
