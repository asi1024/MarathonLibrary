#define PROBLEM "https://judge.yosupo.jp/problem/kth_root_integer"

#include <cstdint>

#include "snippets/number_theory/kth_root_integer.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    uint64_t a;
    int k;
    in >> a >> k;
    out << KthRootInteger(a, k) << '\n';
  }
}
