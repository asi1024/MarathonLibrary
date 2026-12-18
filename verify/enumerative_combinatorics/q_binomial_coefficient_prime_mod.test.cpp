#define PROBLEM "https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod"

#include <algorithm>
#include <vector>

#include <atcoder/modint>

#include "snippets/enumerative_combinatorics/q_binomial_coefficient.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint;

int main() {
  FastInput in;
  FastOutput out;
  int t, m, q;
  in >> t >> m >> q;
  mint::set_mod(m);
  std::vector<int> n(t), k(t);
  int n_max = 0;
  for (int i = 0; i < t; i++) in >> n[i] >> k[i], n_max = std::max(n_max, n[i]);
  const QBinomialCoefficient<mint> binom(q, n_max);
  for (int i = 0; i < t; i++) out << binom.Get(n[i], k[i]).val() << '\n';
}
