#define PROBLEM "https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_inv_2d.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<mint> f(n * m);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> g = FpsInv2D(f, n, m);
  for (int i = 0; i < n * m; i++) out << g[i].val() << (i % m + 1 < m ? ' ' : '\n');
}
