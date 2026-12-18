#define PROBLEM "https://judge.yosupo.jp/problem/many_aplusb_128bit"

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  for (int i = 0; i < t; i++) {
    __int128 a, b;
    in >> a >> b;
    out << a + b << '\n';
  }
}
