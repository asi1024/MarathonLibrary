#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_totient_function"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/number_theory/dirichlet_series.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// phi * 1 = id, so phi = id / 1, with the prefix sums v and v (v + 1) / 2 of 1 and id.
int main() {
  FastInput in;
  FastOutput out;
  int64_t n;
  in >> n;
  std::vector<mint> one, id;
  for (int64_t v : Quotients(n)) {
    one.push_back(v);
    id.push_back(mint(v) * (v + 1) / 2);
  }
  out << DirichletDiv(n, id, one).back().val() << '\n';
}
