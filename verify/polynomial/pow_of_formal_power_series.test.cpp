#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_formal_power_series"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_pow.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  uint64_t m;
  in >> n >> m;
  std::vector<mint> f(n);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> g = FpsPow(f, m, n);
  for (int i = 0; i < n; i++) out << g[i].val() << (i + 1 < n ? ' ' : '\n');
}
