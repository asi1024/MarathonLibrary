#define PROBLEM "https://judge.yosupo.jp/problem/counting_eulerian_circuits"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/linear_algebra/determinant.h"
#include "verify/common/fast_io.h"

constexpr uint64_t MOD = 998244353;

// BEST theorem: the number of spanning trees toward a vertex (the matrix-tree theorem on the
// vertices with edges) times the product of (deg(v) - 1)!, if in- and out-degrees agree.
int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<int> from(m), to(m), out_deg(n), in_deg(n), id(n, -1);
  for (int i = 0; i < m; i++) {
    in >> from[i] >> to[i];
    out_deg[from[i]]++, in_deg[to[i]]++;
  }
  int k = 0;
  for (int v = 0; v < n; v++) {
    if (out_deg[v] != in_deg[v]) {
      out << 0 << '\n';
      return 0;
    }
    if (out_deg[v] > 0) id[v] = k++;
  }
  std::vector<std::vector<uint64_t>> a(k, std::vector<uint64_t>(k));
  for (int i = 0; i < m; i++) {
    const int u = id[from[i]], v = id[to[i]];
    a[u][u]++, a[u][v] += MOD - 1;
  }
  const int r = id[from[0]];
  a.erase(a.begin() + r);
  for (auto& row : a) row.erase(row.begin() + r);
  atcoder::modint998244353 count = Determinant(a);
  for (int v = 0; v < n; v++) {
    for (int i = 1; i < out_deg[v]; i++) count *= i;
  }
  out << count.val() << '\n';
}
