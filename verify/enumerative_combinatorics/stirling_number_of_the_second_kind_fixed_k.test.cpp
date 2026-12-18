#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k"

#include <vector>

#include <atcoder/modint>

#include "snippets/enumerative_combinatorics/stirling_numbers.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, k;
  in >> n >> k;
  const std::vector<mint> s = StirlingSecondColumn<mint>(k, n + 1);
  for (int i = k; i <= n; i++) out << s[i].val() << (i < n ? ' ' : '\n');
}
