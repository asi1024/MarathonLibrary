#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_cliques"

#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/graph/enumerate_cliques.h"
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
  EnumerateCliques(n, edges, [&](const std::vector<int>& clique) {
    mint product = 1;
    for (const int v : clique) product *= x[v];
    sum += product;
  });
  out << sum.val() << '\n';
}
