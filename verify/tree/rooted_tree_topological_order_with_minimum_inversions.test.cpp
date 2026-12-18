#define PROBLEM "https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/min_inversion_topological_order.h"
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
  std::vector<long long> c(n), d(n);
  for (auto& x : c) in >> x;
  for (auto& x : d) in >> x;
  const std::vector<int> order = MinInversionTopologicalOrder(CsrGraph<int>(n, edges), 0, c, d);
  long long x = 0, sum_d = 0;
  for (const int v : order) x += c[v] * sum_d, sum_d += d[v];
  out << x << '\n';
  for (int i = 0; i < n; i++) out << order[i] << (i + 1 < n ? ' ' : '\n');
}
