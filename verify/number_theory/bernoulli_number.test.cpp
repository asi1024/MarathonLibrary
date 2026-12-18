#define PROBLEM "https://judge.yosupo.jp/problem/bernoulli_number"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_inv.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// B_i = i! [x^i] x / (e^x - 1), the inverse of (e^x - 1) / x = the sum of x^i / (i + 1)!.
int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> fact(n + 2), f(n + 1);
  fact[0] = 1;
  for (int i = 1; i <= n + 1; i++) fact[i] = fact[i - 1] * i;
  f[n] = fact[n + 1].inv();
  for (int i = n; i > 0; i--) f[i - 1] = f[i] * (i + 1);
  const std::vector<mint> g = FpsInv(f, n + 1);
  for (int i = 0; i <= n; i++) out << (g[i] * fact[i]).val() << (i < n ? ' ' : '\n');
}
