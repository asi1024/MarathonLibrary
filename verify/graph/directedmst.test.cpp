#define PROBLEM "https://judge.yosupo.jp/problem/directedmst"

#include <tuple>
#include <vector>

#include "snippets/graph/directed_mst.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m, s;
  in >> n >> m >> s;
  std::vector<std::tuple<int, int, long long>> edges(m);
  for (auto& [a, b, c] : edges) in >> a >> b >> c;
  const auto [total, parent] = DirectedMst(n, s, edges);
  out << total << '\n';
  for (int v = 0; v < n; v++) out << parent[v] << (v + 1 < n ? ' ' : '\n');
}
