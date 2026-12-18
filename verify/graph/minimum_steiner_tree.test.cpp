#define PROBLEM "https://judge.yosupo.jp/problem/minimum_steiner_tree"

#include <tuple>
#include <vector>

#include "snippets/graph/minimum_steiner_tree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m, k;
  in >> n >> m;
  std::vector<std::tuple<int, int, int>> edges(m);
  for (auto& [a, b, c] : edges) in >> a >> b >> c;
  in >> k;
  std::vector<int> terminals(k);
  for (int& x : terminals) in >> x;
  const auto [total, tree] = MinimumSteinerTree(n, edges, terminals);
  out << total << ' ' << int(tree.size()) << '\n';
  for (const int e : tree) out << e << ' ';
  out << '\n';
}
