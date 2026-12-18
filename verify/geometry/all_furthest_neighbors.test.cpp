#define PROBLEM "https://judge.yosupo.jp/problem/all_furthest_neighbors"

#include <utility>
#include <vector>

#include "snippets/geometry/furthest_neighbors.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  for (int k = 0; k < t; k++) {
    int n;
    in >> n;
    std::vector<std::pair<long long, long long>> p(n);
    for (auto& [x, y] : p) in >> x >> y;
    const std::vector<int> f = FurthestNeighbors(p);
    for (int i = 0; i < n; i++) out << f[i] << (i + 1 < n ? ' ' : '\n');
  }
}
