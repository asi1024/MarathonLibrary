#define PROBLEM "https://judge.yosupo.jp/problem/sqrt_of_formal_power_series_sparse"

#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_sparse.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, k;
  in >> n >> k;
  std::vector<std::pair<int, mint>> f(k);
  for (auto& [i, c] : f) {
    int v;
    in >> i >> v;
    c = mint::raw(v);
  }
  const std::vector<mint> g = SparseFpsSqrt(f, n);
  if (g.empty()) {
    out << "-1\n";
    return 0;
  }
  for (int i = 0; i < n; i++) out << g[i].val() << (i + 1 < n ? ' ' : '\n');
}
