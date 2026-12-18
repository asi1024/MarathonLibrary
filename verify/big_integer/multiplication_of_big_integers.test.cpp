#define PROBLEM "https://judge.yosupo.jp/problem/multiplication_of_big_integers"

#include <string>

#include "snippets/big_integer/big_integer.h"
#include "verify/common/fast_io.h"

using Int = BigInteger<>;

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  std::string a, b;
  while (t--) {
    in >> a >> b;
    out << (Int(a) * Int(b)).ToString() << '\n';
  }
}
