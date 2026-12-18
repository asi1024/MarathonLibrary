#define PROBLEM "https://judge.yosupo.jp/problem/dirichlet_inverse_and_prefix_sums"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/number_theory/dirichlet_series.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    int64_t n;
    in >> n;
    const int k = Quotients(n).size();
    std::vector<mint> f(k), one(k, 1);  // one: the prefix sums of the unit, 1 at n = 1
    for (auto& x : f) {
      uint32_t v;
      in >> v;
      x = mint::raw(v);
    }
    const auto g = DirichletDiv(n, one, f);
    for (int i = 0; i < k; i++) out << g[i].val() << (i + 1 < k ? ' ' : '\n');
  }
}
