#define PROBLEM "https://judge.yosupo.jp/problem/general_matching"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/general_matching.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::pair<int, int>> edges(2 * m);
  for (int i = 0; i < m; i++) {
    int u, v;
    in >> u >> v;
    edges[2 * i] = {u, v};
    edges[2 * i + 1] = {v, u};
  }
  const std::vector<int> mate = GeneralMatching(CsrGraph<int>(n, edges));
  int size = 0;
  for (int v = 0; v < n; v++) size += v < mate[v];
  out << size << '\n';
  for (int v = 0; v < n; v++) {
    if (v < mate[v]) out << v << ' ' << mate[v] << '\n';
  }
}
