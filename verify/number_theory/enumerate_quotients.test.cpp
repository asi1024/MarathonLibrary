#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_quotients"

#include <cstdint>

#include "snippets/number_theory/dirichlet_series.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int64_t n;
  in >> n;
  const auto q = Quotients(n);
  out << q.size() << '\n';
  for (size_t i = 0; i < q.size(); i++) out << q[i] << (i + 1 < q.size() ? ' ' : '\n');
}
