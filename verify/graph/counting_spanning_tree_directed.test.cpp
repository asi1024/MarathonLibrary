#define PROBLEM "https://judge.yosupo.jp/problem/counting_spanning_tree_directed"

#include <cstdint>
#include <vector>

#include "snippets/linear_algebra/determinant.h"
#include "verify/common/fast_io.h"

constexpr uint64_t MOD = 998244353;

// Matrix-tree theorem: the determinant of in-degrees minus adjacency, without row and column r.
// A loop adds 1 + (MOD - 1) = 0 to its entry.
int main() {
  FastInput in;
  FastOutput out;
  int n, m, r;
  in >> n >> m >> r;
  std::vector<std::vector<uint64_t>> a(n, std::vector<uint64_t>(n));
  for (int i = 0; i < m; i++) {
    int u, v;
    in >> u >> v;
    a[v][v]++, a[u][v] += MOD - 1;
  }
  a.erase(a.begin() + r);
  for (auto& row : a) row.erase(row.begin() + r);
  out << Determinant(a) << '\n';
}
