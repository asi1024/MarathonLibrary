#define PROBLEM "https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/shift_of_sampling_points.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, m, c;
  in >> n >> m >> c;
  std::vector<mint> f(n);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> res = ShiftOfSamplingPoints(f, mint(c), m);
  for (int i = 0; i < m; i++) out << res[i].val() << (i + 1 < m ? ' ' : '\n');
}
