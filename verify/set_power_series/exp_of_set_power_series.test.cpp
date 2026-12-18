#define PROBLEM "https://judge.yosupo.jp/problem/exp_of_set_power_series"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/set_power_series/set_power_series_exp.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  const int size = 1 << n;
  std::vector<mint> b(size);
  for (auto& x : b) {
    uint32_t v;
    in >> v;
    x = mint::raw(v);
  }
  const auto c = SetPowerSeriesExp(b);
  for (int i = 0; i < size; i++) out << c[i].val() << (i + 1 < size ? ' ' : '\n');
}
