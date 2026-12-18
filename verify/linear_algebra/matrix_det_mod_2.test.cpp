#define PROBLEM "https://judge.yosupo.jp/problem/matrix_det_mod_2"

#include <string>

#include "snippets/linear_algebra/f2_matrix.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  F2Matrix a(n, n);
  std::string s;
  for (int i = 0; i < n; i++) {
    in >> s;
    a.SetRow(i, s);
  }
  out << (a.Rank() == n) << '\n';
}
