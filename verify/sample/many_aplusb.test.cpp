#define PROBLEM "https://judge.yosupo.jp/problem/many_aplusb"

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  for (int i = 0; i < t; i++) {
    long long a, b;
    in >> a >> b;
    out << a + b << '\n';
  }
}
