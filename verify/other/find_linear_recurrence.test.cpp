#define PROBLEM "https://judge.yosupo.jp/problem/find_linear_recurrence"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/berlekamp_massey.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// a_i = c_1 a_(i-1) + ... + c_d a_(i-d) for c_j = -C[j], C the recurrence BerlekampMassey finds.
int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> a(n);
  for (mint& x : a) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> c = BerlekampMassey(a);
  const int d = c.size() - 1;
  out << d << '\n';
  for (int j = 1; j <= d; j++) out << (-c[j]).val() << (j < d ? ' ' : '\n');
  if (d == 0) out << '\n';
}
