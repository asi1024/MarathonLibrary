#define PROBLEM "https://judge.yosupo.jp/problem/manhattanmst"

#include <atcoder/dsu>

#include <algorithm>
#include <utility>
#include <vector>

#include "snippets/geometry/manhattan_mst.h"
#include "verify/common/fast_io.h"

// Kruskal's algorithm on the candidate edges.
int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::pair<long long, long long>> p(n);
  for (auto& [x, y] : p) in >> x >> y;
  auto edges = ManhattanMstEdges(p);
  std::sort(edges.begin(), edges.end());
  atcoder::dsu uf(n);
  long long total = 0;
  std::vector<std::pair<int, int>> tree;
  for (const auto& [w, i, j] : edges) {
    if (uf.same(i, j)) continue;
    uf.merge(i, j);
    total += w;
    tree.push_back({i, j});
  }
  out << total << '\n';
  for (const auto [i, j] : tree) out << i << ' ' << j << '\n';
}
