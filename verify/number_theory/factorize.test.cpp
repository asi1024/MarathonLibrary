#define PROBLEM "https://judge.yosupo.jp/problem/factorize"

#include <cstdint>

#include "snippets/number_theory/factorize.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  for (int i = 0; i < q; i++) {
    uint64_t a;
    in >> a;
    const auto factors = Factorize(a);
    out << factors.size();
    for (uint64_t p : factors) out << ' ' << p;
    out << '\n';
  }
}
