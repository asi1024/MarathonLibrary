#define PROBLEM "https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/bostan_mori.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int d, m;
  uint64_t k;
  in >> d >> k >> m;
  std::vector<mint> a(d), q(d + 1);
  for (mint& x : a) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  q[0] = 1;
  for (int j = 1; j <= d; j++) {
    int v;
    in >> v;
    q[j] = -mint::raw(v);
  }
  const std::vector<mint> r = LinearRecurrenceRange(a, q, k, m);
  for (int i = 0; i < m; i++) out << r[i].val() << (i + 1 < m ? ' ' : '\n');
}
