#define PROBLEM "https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod"

#include <algorithm>
#include <vector>

#include <atcoder/modint>

#include "verify/common/fast_io.h"

using mint = atcoder::modint;

// n < m, so C(n, k) = n! / (k! (n - k)!) from tables up to the largest n.
int main() {
  FastInput in;
  FastOutput out;
  int t, m;
  in >> t >> m;
  mint::set_mod(m);
  std::vector<int> n(t), k(t);
  int n_max = 0;
  for (int i = 0; i < t; i++) in >> n[i] >> k[i], n_max = std::max(n_max, n[i]);
  std::vector<mint> fact(n_max + 1), ifact(n_max + 1);
  fact[0] = 1;
  for (int i = 1; i <= n_max; i++) fact[i] = fact[i - 1] * mint::raw(i);
  ifact[n_max] = fact[n_max].inv();
  for (int i = n_max; i > 0; i--) ifact[i - 1] = ifact[i] * mint::raw(i);
  for (int i = 0; i < t; i++) {
    const mint c = k[i] > n[i] ? 0 : fact[n[i]] * ifact[k[i]] * ifact[n[i] - k[i]];
    out << c.val() << '\n';
  }
}
