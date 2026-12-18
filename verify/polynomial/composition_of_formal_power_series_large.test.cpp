#define PROBLEM "https://judge.yosupo.jp/problem/composition_of_formal_power_series_large"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_composition.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> f(n), g(n);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  for (mint& x : g) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> h = FpsComposition(f, g, n);
  for (int i = 0; i < n; i++) out << h[i].val() << (i + 1 < n ? ' ' : '\n');
}
