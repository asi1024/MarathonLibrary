#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind"

#include <vector>

#include <atcoder/modint>

#include "snippets/enumerative_combinatorics/stirling_numbers.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  const std::vector<mint> s = StirlingSecondRow<mint>(n);
  for (int k = 0; k <= n; k++) out << s[k].val() << (k < n ? ' ' : '\n');
}
