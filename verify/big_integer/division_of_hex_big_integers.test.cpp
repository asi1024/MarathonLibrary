#define PROBLEM "https://judge.yosupo.jp/problem/division_of_hex_big_integers"

#include <string>

#include "snippets/big_integer/big_integer.h"
#include "verify/common/fast_io.h"

using Int = BigInteger<16>;

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  std::string a, b;
  while (t--) {
    in >> a >> b;
    const auto [q, r] = DivMod(Int(a), Int(b));
    out << q.ToString() << ' ' << r.ToString() << '\n';
  }
}
