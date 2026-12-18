#define PROBLEM "https://judge.yosupo.jp/problem/sharp_p_subset_sum"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_exp.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// The product of (1 + x^s_i) = exp(the sum of log(1 + x^s_i)), with log(1 + x^s) the sum of
// (-1)^(j + 1) x^(s j) / j over j >= 1: O(T log T) terms over the distinct values s <= T.
int main() {
  FastInput in;
  FastOutput out;
  int n, t;
  in >> n >> t;
  std::vector<int> cnt(t + 1);
  for (int i = 0; i < n; i++) {
    int s;
    in >> s;
    cnt[s]++;
  }
  std::vector<mint> inv(t + 1), f(t + 1);
  inv[1] = 1;
  for (int j = 2; j <= t; j++) inv[j] = -inv[mint::mod() % j] * (mint::mod() / j);
  for (int s = 1; s <= t; s++) {
    if (cnt[s] == 0) continue;
    const mint c = cnt[s];
    for (int j = 1, k = s; k <= t; j++, k += s) f[k] += (j % 2 ? c : -c) * inv[j];
  }
  const std::vector<mint> g = FpsExp(f, t + 1);
  for (int i = 1; i <= t; i++) out << g[i].val() << (i < t ? ' ' : '\n');
}
