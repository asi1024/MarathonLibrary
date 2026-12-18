#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_taylor_shift"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/taylor_shift.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, c;
  in >> n >> c;
  std::vector<mint> f(n);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> g = TaylorShift(f, mint(c));
  for (int i = 0; i < n; i++) out << g[i].val() << (i + 1 < n ? ' ' : '\n');
}
