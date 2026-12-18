#define PROBLEM "https://judge.yosupo.jp/problem/matrix_product_mod_2"

#include <string>

#include "snippets/linear_algebra/f2_matrix.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m, k;
  in >> n >> m >> k;
  F2Matrix a(n, m), b(m, k);
  std::string s;
  for (int i = 0; i < n; i++) {
    in >> s;
    a.SetRow(i, s);
  }
  for (int i = 0; i < m; i++) {
    in >> s;
    b.SetRow(i, s);
  }
  const F2Matrix c = a * b;
  for (int i = 0; i < n; i++) out << c.RowString(i) << '\n';
}
