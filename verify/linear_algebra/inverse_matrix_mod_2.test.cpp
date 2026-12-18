#define PROBLEM "https://judge.yosupo.jp/problem/inverse_matrix_mod_2"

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
  const auto inverse = a.Inverse();
  if (!inverse) {
    out << "-1\n";
    return 0;
  }
  for (int i = 0; i < n; i++) out << inverse->RowString(i) << '\n';
}
