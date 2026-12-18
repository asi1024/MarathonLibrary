#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_composite_set_power_series"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/set_power_series/set_power_series_composite.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int m, n;
  in >> m >> n;
  std::vector<mint> f(m), s(1 << n);
  for (auto& x : f) {
    uint32_t v;
    in >> v;
    x = mint::raw(v);
  }
  for (auto& x : s) {
    uint32_t v;
    in >> v;
    x = mint::raw(v);
  }
  const auto c = SetPowerSeriesComposite(f, s);
  for (int i = 0; i < (1 << n); i++) out << c[i].val() << (i + 1 < (1 << n) ? ' ' : '\n');
}
