#define PROBLEM "https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification"

#include <algorithm>
#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/rooted_tree_isomorphism.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::pair<int, int>> edges(2 * n - 2);
  for (int v = 1; v < n; v++) {
    int p;
    in >> p;
    edges[2 * v - 2] = {p, v};
    edges[2 * v - 1] = {v, p};
  }
  const std::vector<int> id = RootedTreeIsomorphism(CsrGraph<int>(n, edges), 0);
  out << *std::max_element(id.begin(), id.end()) + 1 << '\n';
  for (int v = 0; v < n; v++) out << id[v] << (v + 1 < n ? ' ' : '\n');
}
