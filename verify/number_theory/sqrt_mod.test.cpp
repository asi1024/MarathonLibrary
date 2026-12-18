#define PROBLEM "https://judge.yosupo.jp/problem/sqrt_mod"

#include <cstdint>

#include "snippets/number_theory/sqrt_mod.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    uint32_t y, p;
    in >> y >> p;
    out << SqrtMod(y, p) << '\n';
  }
}
