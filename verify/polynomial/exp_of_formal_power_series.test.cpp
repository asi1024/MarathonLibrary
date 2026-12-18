#define PROBLEM "https://judge.yosupo.jp/problem/exp_of_formal_power_series"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_exp.h"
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
  const std::vector<mint> g = FpsExp(f, n);
  for (int i = 0; i < n; i++) out << g[i].val() << (i + 1 < n ? ' ' : '\n');
}
