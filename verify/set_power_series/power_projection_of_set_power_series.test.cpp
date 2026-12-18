#define PROBLEM "https://judge.yosupo.jp/problem/power_projection_of_set_power_series"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/set_power_series/set_power_series_power_projection.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<mint> s(1 << n), w(1 << n);
  for (auto& x : s) {
    uint32_t v;
    in >> v;
    x = mint::raw(v);
  }
  for (auto& x : w) {
    uint32_t v;
    in >> v;
    x = mint::raw(v);
  }
  const auto p = SetPowerSeriesPowerProjection(s, w, m);
  for (int i = 0; i < m; i++) out << p[i].val() << (i + 1 < m ? ' ' : '\n');
  if (m == 0) out << '\n';
}
