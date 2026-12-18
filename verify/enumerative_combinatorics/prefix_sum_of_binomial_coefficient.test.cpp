#define PROBLEM "https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient"

#include <algorithm>
#include <cmath>
#include <vector>

#include <atcoder/modint>

#include "snippets/enumerative_combinatorics/binomial_prefix_sum.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  std::vector<int> n(t), k(t);
  int n_max = 0;
  for (int i = 0; i < t; i++) in >> n[i] >> k[i], n_max = std::max(n_max, n[i]);
  const BinomialPrefixSum<mint> sum(n_max, std::max(1, int(2 * n_max / std::sqrt(t))));
  for (int i = 0; i < t; i++) out << sum.Get(n[i], k[i]).val() << '\n';
}
