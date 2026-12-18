#define PROBLEM "https://judge.yosupo.jp/problem/discrete_logarithm_mod"

#include <cstdint>

#include "snippets/number_theory/discrete_logarithm.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    uint32_t x, y, m;
    in >> x >> y >> m;
    out << DiscreteLog(x, y, m) << '\n';
  }
}
