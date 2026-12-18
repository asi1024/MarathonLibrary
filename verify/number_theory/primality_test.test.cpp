#define PROBLEM "https://judge.yosupo.jp/problem/primality_test"

#include <cstdint>

#include "snippets/number_theory/is_prime.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  for (int i = 0; i < q; i++) {
    uint64_t n;
    in >> n;
    out << (IsPrime(n) ? "Yes\n" : "No\n");
  }
}
