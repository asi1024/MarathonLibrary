#define PROBLEM "https://judge.yosupo.jp/problem/k_shortest_walk"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/k_shortest_walks.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m, s, t, k;
  in >> n >> m >> s >> t >> k;
  std::vector<std::pair<int, std::pair<int, int>>> edges(m);
  for (auto& [a, e] : edges) in >> a >> e.first >> e.second;
  const std::vector<long long> lengths =
      KShortestWalks(CsrGraph<std::pair<int, int>>(n, edges), s, t, k);
  for (int i = 0; i < k; i++) out << (i < (int)lengths.size() ? lengths[i] : -1) << '\n';
}
