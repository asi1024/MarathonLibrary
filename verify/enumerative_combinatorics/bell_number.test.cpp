#define PROBLEM "https://judge.yosupo.jp/problem/bell_number"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_exp.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// B_i = i! [x^i] exp(e^x - 1), e^x - 1 = the sum of x^i / i! over i >= 1.
int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> fact(n + 1), f(n + 1);
  fact[0] = 1;
  for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
  f[n] = fact[n].inv();
  for (int i = n; i > 1; i--) f[i - 1] = f[i] * i;
  f[0] = 0;
  const std::vector<mint> g = FpsExp(f, n + 1);
  for (int i = 0; i <= n; i++) out << (g[i] * fact[i]).val() << (i < n ? ' ' : '\n');
}
