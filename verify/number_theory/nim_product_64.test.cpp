#define PROBLEM "https://judge.yosupo.jp/problem/nim_product_64"

#include <cstdint>

#include "snippets/number_theory/nim_product.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  while (t--) {
    uint64_t a, b;
    in >> a >> b;
    out << NimProduct(a, b) << '\n';
  }
}
