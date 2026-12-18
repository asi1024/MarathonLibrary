#define PROBLEM "https://judge.yosupo.jp/problem/convex_layers"

#include <utility>
#include <vector>

#include "snippets/geometry/convex_layers.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::pair<long long, long long>> ps(n);
  for (auto& [x, y] : ps) in >> x >> y;
  for (int k : ConvexLayers(ps)) out << k + 1 << '\n';
}
