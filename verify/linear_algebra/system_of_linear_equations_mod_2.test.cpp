#define PROBLEM "https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2"

#include <string>

#include "snippets/linear_algebra/f2_matrix.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  F2Matrix a(n, m + 1);  // [A | b]
  std::string s;
  for (int i = 0; i < n; i++) {
    in >> s;
    a.SetRow(i, s);
  }
  in >> s;
  for (int i = 0; i < n; i++) {
    if (s[i] == '1') a.Flip(i, m);
  }
  const F2Matrix x = a.LinearEquation();
  if (x.n == 0) {
    out << "-1\n";
    return 0;
  }
  out << x.n - 1 << '\n';
  for (int i = 0; i < x.n; i++) out << x.RowString(i) << '\n';
}
