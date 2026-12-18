#define PROBLEM "https://judge.yosupo.jp/problem/static_convex_hull"

#include <utility>
#include <vector>

#include "snippets/geometry/convex_hull.h"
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
    const std::vector<int> h = ConvexHull(p);
    out << h.size() << '\n';
    for (const int i : h) out << p[i].first << ' ' << p[i].second << '\n';
  }
}
