#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial"

#include <cstdint>

#include <atcoder/modint>

#include "snippets/other/sum_of_exponential_times_polynomial.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int r, d;
  uint64_t n;
  in >> r >> d >> n;
  out << SumOfExponentialTimesPolynomial(mint::raw(r), d, n).val() << '\n';
}
