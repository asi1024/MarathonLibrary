#define PROBLEM "https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree"

#include <tuple>
#include <vector>

#include "snippets/graph/minimum_diameter_spanning_tree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::tuple<int, int, int>> edges(m);
  for (auto& [a, b, c] : edges) in >> a >> b >> c;
  const auto [diameter, tree] = MinimumDiameterSpanningTree(n, edges);
  out << diameter << '\n';
  for (int i = 0; i < n - 1; i++) out << tree[i] << (i + 2 < n ? ' ' : '\n');
}
