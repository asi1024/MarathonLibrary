#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_triangles"

#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/graph/enumerate_triangles.h"
#include "verify/common/fast_io.h"

int main() {
  using mint = atcoder::modint998244353;
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<mint> x(n);
  for (auto& xi : x) {
    int value;
    in >> value;
    xi = value;
  }
  std::vector<std::pair<int, int>> edges(m);
  for (auto& [u, v] : edges) in >> u >> v;
  mint sum = 0;
  EnumerateTriangles(n, edges, [&](int a, int b, int c) { sum += x[a] * x[b] * x[c]; });
  out << sum.val() << '\n';
}
