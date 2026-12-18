#define PROBLEM "https://judge.yosupo.jp/problem/primitive_root"

#include <cstdint>

#include "snippets/number_theory/primitive_root.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  for (int i = 0; i < q; i++) {
    uint64_t p;
    in >> p;
    out << PrimitiveRoot(p) << '\n';
  }
}
