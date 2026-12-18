#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/chirp_z.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, a, r;
  in >> n >> a >> r;
  std::vector<mint> y(n);
  for (mint& x : y) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> f = InverseChirpZ(y, mint(a), mint(r));
  for (int i = 0; i < n; i++) out << f[i].val() << (i + 1 < n ? ' ' : '\n');
  if (n == 0) out << '\n';
}
