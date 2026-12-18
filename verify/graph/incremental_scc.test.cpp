#define PROBLEM "https://judge.yosupo.jp/problem/incremental_scc"

#include <utility>
#include <vector>

#include <atcoder/dsu>
#include <atcoder/modint>

#include "snippets/graph/incremental_scc.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<mint> sum(n);  // the sum of x over the component, at its leader
  for (int i = 0; i < n; i++) {
    int x;
    in >> x;
    sum[i] = x;
  }
  std::vector<std::pair<int, int>> edges(m);
  for (auto& [a, b] : edges) in >> a >> b;
  const std::vector<int> time = IncrementalScc(n, edges);
  std::vector<int> start(m + 2, 0), order(m);  // the edges by time
  for (int i = 0; i < m; i++) start[time[i] + 1]++;
  for (int t = 0; t <= m; t++) start[t + 1] += start[t];
  for (int i = 0; i < m; i++) order[start[time[i]]++] = i;
  atcoder::dsu uf(n);
  mint answer = 0;
  for (int t = 0, k = 0; t < m; t++) {
    for (; k < m && time[order[k]] == t; k++) {
      const int a = uf.leader(edges[order[k]].first), b = uf.leader(edges[order[k]].second);
      if (a == b) continue;
      answer += sum[a] * sum[b];
      sum[uf.merge(a, b)] = sum[a] + sum[b];
    }
    out << answer.val() << '\n';
  }
}
