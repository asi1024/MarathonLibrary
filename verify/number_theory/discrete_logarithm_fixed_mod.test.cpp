#define PROBLEM "https://judge.yosupo.jp/problem/discrete_logarithm_fixed_mod"

#include <cstdint>

#include "snippets/number_theory/prime_discrete_logarithm.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  uint32_t p, g;
  int n;
  in >> p >> g >> n;
  const PrimeDiscreteLog dlog(p, g);
  while (n--) {
    uint32_t a;
    in >> a;
    out << dlog.Log(a) << '\n';
  }
}
