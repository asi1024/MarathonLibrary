#define PROBLEM "https://judge.yosupo.jp/problem/general_weighted_matching"

#include "snippets/graph/general_weighted_matching.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  GeneralWeightedMatching<long long> matching(n);
  for (int i = 0; i < m; i++) {
    int u, v, w;
    in >> u >> v >> w;
    matching.AddEdge(u, v, w);
  }
  const long long weight = matching.Solve();
  int size = 0;
  for (int v = 0; v < n; v++) size += v < matching.Mate(v);
  out << size << ' ' << weight << '\n';
  for (int v = 0; v < n; v++) {
    if (v < matching.Mate(v)) out << v << ' ' << matching.Mate(v) << '\n';
  }
}
