#define PROBLEM "https://judge.yosupo.jp/problem/number_of_subsequences"

#include <vector>

#include <atcoder/modint>

#include "snippets/enumerative_combinatorics/distinct_subsequences.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<int> a(n);
  for (int& x : a) in >> x;
  out << (DistinctSubsequences<mint>(a)[n] - 1).val() << '\n';
}
