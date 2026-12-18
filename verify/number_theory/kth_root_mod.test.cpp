#define PROBLEM "https://judge.yosupo.jp/problem/kth_root_mod"

#include <cstdint>

#include "snippets/number_theory/kth_root_mod.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    uint32_t k, y, p;
    in >> k >> y >> p;
    out << KthRootMod(k, y, p) << '\n';
  }
}
