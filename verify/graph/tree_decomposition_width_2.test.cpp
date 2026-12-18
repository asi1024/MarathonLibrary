#define PROBLEM "https://judge.yosupo.jp/problem/tree_decomposition_width_2"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "snippets/graph/tree_decomposition_width_2.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  std::string p, tw;
  int n, m;
  in >> p >> tw >> n >> m;
  std::vector<std::pair<int, int>> edges(m);
  for (auto& [u, v] : edges) {
    in >> u >> v;
    u--, v--;
  }
  const TreeDecompositionWidth2 td(n, edges);
  if ((int)td.order.size() < n) {
    out << "-1\n";
    return 0;
  }
  int width = 0;
  for (const auto& [a, b] : td.neighbors) width = std::max(width, (a >= 0) + (b >= 0));
  out << "s td " << n << ' ' << width << ' ' << n << '\n';
  for (int v = 0; v < n; v++) {
    out << "b " << v + 1 << ' ' << v + 1;
    for (const int u : td.neighbors[v]) {
      if (u >= 0) out << ' ' << u + 1;
    }
    out << '\n';
  }
  int root = -1;  // the roots of the components are joined to the first one
  for (int v = 0; v < n; v++) {
    if (td.parent[v] >= 0) {
      out << v + 1 << ' ' << td.parent[v] + 1 << '\n';
    } else if (root < 0) {
      root = v;
    } else {
      out << v + 1 << ' ' << root + 1 << '\n';
    }
  }
}
