#define PROBLEM "https://judge.yosupo.jp/problem/tree_diameter"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/tree_diameter.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::pair<int, std::pair<int, int>>> edges;
  edges.reserve(2 * (n - 1));
  for (int i = 0; i < n - 1; i++) {
    int a, b, c;
    in >> a >> b >> c;
    edges.push_back({a, {b, c}});
    edges.push_back({b, {a, c}});
  }
  const auto [length, path] = TreeDiameter(CsrGraph<std::pair<int, int>>(n, edges));
  const int y = path.size();
  out << length << ' ' << y << '\n';
  for (int i = 0; i < y; i++) out << path[i] << (i + 1 < y ? ' ' : '\n');
}
