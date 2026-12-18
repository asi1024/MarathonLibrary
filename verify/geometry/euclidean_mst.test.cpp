#define PROBLEM "https://judge.yosupo.jp/problem/euclidean_mst"

#include <atcoder/dsu>

#include <algorithm>
#include <tuple>
#include <utility>
#include <vector>

#include "snippets/geometry/delaunay_triangulation.h"
#include "verify/common/fast_io.h"

// Kruskal's algorithm on the Delaunay edges, by squared length.
int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::pair<long long, long long>> p(n);
  for (auto& [x, y] : p) in >> x >> y;
  std::vector<std::tuple<long long, int, int>> edges;
  for (const auto [i, j] : DelaunayTriangulation(p)) {
    const long long dx = p[i].first - p[j].first, dy = p[i].second - p[j].second;
    edges.push_back({dx * dx + dy * dy, i, j});
  }
  std::sort(edges.begin(), edges.end());
  atcoder::dsu uf(n);
  for (const auto& [w, i, j] : edges) {
    if (uf.same(i, j)) continue;
    uf.merge(i, j);
    out << i << ' ' << j << '\n';
  }
}
