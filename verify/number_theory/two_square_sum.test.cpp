#define PROBLEM "https://judge.yosupo.jp/problem/two_square_sum"

#include <cstdint>

#include "snippets/number_theory/two_square_sum.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  for (int i = 0; i < q; i++) {
    uint64_t n;
    in >> n;
    const auto pairs = TwoSquareSum(n);
    out << pairs.size() << '\n';
    for (const auto& [a, b] : pairs) out << a << ' ' << b << '\n';
  }
}
