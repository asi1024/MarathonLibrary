#define PROBLEM "https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences"

#include <vector>

#include <atcoder/modint>

#include "snippets/enumerative_combinatorics/count_increasing_sequences.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<int> a(n), b(n);
  for (int& x : a) in >> x;
  for (int& x : b) in >> x;
  out << CountIncreasingSequences<mint>(a, b).val() << '\n';
}
