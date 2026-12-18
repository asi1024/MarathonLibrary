#define PROBLEM "https://judge.yosupo.jp/problem/counting_spanning_tree_undirected"

#include <cstdint>
#include <vector>

#include "snippets/linear_algebra/determinant.h"
#include "verify/common/fast_io.h"

constexpr uint64_t MOD = 998244353;

// Matrix-tree theorem: the determinant of the Laplacian without row and column 0. A loop adds
// 2 + 2 (MOD - 1) = 0 to its entry.
int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::vector<uint64_t>> a(n, std::vector<uint64_t>(n));
  for (int i = 0; i < m; i++) {
    int u, v;
    in >> u >> v;
    a[u][u]++, a[v][v]++, a[u][v] += MOD - 1, a[v][u] += MOD - 1;
  }
  a.erase(a.begin());
  for (auto& row : a) row.erase(row.begin());
  out << Determinant(a) << '\n';
}
