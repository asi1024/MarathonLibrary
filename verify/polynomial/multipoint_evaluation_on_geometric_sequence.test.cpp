#define PROBLEM "https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/chirp_z.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, m, a, r;
  in >> n >> m >> a >> r;
  std::vector<mint> f(n);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> res = ChirpZ(f, mint(a), mint(r), m);
  for (int i = 0; i < m; i++) out << res[i].val() << (i + 1 < m ? ' ' : '\n');
}
