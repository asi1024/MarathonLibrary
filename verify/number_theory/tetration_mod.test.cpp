#define PROBLEM "https://judge.yosupo.jp/problem/tetration_mod"

#include <cstdint>

#include "snippets/number_theory/tetration_mod.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    uint32_t a, b, m;
    in >> a >> b >> m;
    out << TetrationMod(a, b, m) << '\n';
  }
}
