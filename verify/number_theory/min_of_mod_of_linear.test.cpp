#define PROBLEM "https://judge.yosupo.jp/problem/min_of_mod_of_linear"

#include "snippets/number_theory/min_of_mod_of_linear.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  for (int i = 0; i < t; i++) {
    long long n, m, a, b;
    in >> n >> m >> a >> b;
    out << MinOfModOfLinear(n, m, a, b) << '\n';
  }
}
