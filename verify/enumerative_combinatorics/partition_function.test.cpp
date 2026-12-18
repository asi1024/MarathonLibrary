#define PROBLEM "https://judge.yosupo.jp/problem/partition_function"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_inv.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// The sum of p_i x^i = 1 / the product of (1 - x^k) over k >= 1, and that product is the sum of
// (-1)^k x^(k (3k - 1) / 2) over all integers k by Euler's pentagonal number theorem.
int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> f(n + 1);
  f[0] = 1;
  for (int k = 1; k * (3 * k - 1) / 2 <= n; k++) {
    const mint c = k % 2 ? -1 : 1;
    f[k * (3 * k - 1) / 2] = c;
    if (k * (3 * k + 1) / 2 <= n) f[k * (3 * k + 1) / 2] = c;
  }
  const std::vector<mint> p = FpsInv(f, n + 1);
  for (int i = 0; i <= n; i++) out << p[i].val() << (i < n ? ' ' : '\n');
}
