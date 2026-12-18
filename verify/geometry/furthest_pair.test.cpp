#define PROBLEM "https://judge.yosupo.jp/problem/furthest_pair"

#include <utility>
#include <vector>

#include "snippets/geometry/furthest_pair.h"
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
    const auto [i, j] = FurthestPair(p);
    out << i << ' ' << j << '\n';
  }
}
