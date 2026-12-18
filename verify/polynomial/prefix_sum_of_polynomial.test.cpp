#define PROBLEM "https://judge.yosupo.jp/problem/prefix_sum_of_polynomial"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/polynomial_prefix_sum.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> f(n);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> g = PolynomialPrefixSum(f);
  for (int i = 0; i <= n; i++) out << g[i].val() << (i < n ? ' ' : '\n');
}
