#define PROBLEM "https://judge.yosupo.jp/problem/two_sat"

#include <string>
#include <vector>

#include <atcoder/twosat>

#include "verify/common/fast_io.h"

// The input is "p cnf N M" and M clauses "a b 0", a literal v > 0 being x_v and -v its negation.
int main() {
  FastInput in;
  FastOutput out;
  std::string p, cnf;
  int n, m;
  in >> p >> cnf >> n >> m;
  atcoder::two_sat sat(n);
  for (int i = 0; i < m; i++) {
    int a, b, zero;
    in >> a >> b >> zero;
    sat.add_clause((a > 0 ? a : -a) - 1, a > 0, (b > 0 ? b : -b) - 1, b > 0);
  }
  if (!sat.satisfiable()) {
    out << "s UNSATISFIABLE\n";
    return 0;
  }
  const std::vector<bool> answer = sat.answer();
  out << "s SATISFIABLE\nv";
  for (int i = 1; i <= n; i++) out << ' ' << (answer[i - 1] ? i : -i);
  out << " 0\n";
}
