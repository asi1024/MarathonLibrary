#define PROBLEM "https://judge.yosupo.jp/problem/sqrt_of_formal_power_series"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_sqrt.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> f(n);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> g = FpsSqrt(f, n);
  if (g.empty()) out << "-1\n";
  for (int i = 0; i < int(g.size()); i++) out << g[i].val() << (i + 1 < n ? ' ' : '\n');
}
