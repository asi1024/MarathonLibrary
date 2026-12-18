#define PROBLEM "https://judge.yosupo.jp/problem/matrix_rank_mod_2"

#include <string>

#include "snippets/linear_algebra/f2_matrix.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  F2Matrix a(n, m);
  std::string s;
  for (int i = 0; i < n && m > 0; i++) {
    in >> s;
    a.SetRow(i, s);
  }
  out << a.Rank() << '\n';
}
