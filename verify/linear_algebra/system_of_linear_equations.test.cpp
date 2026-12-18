#define PROBLEM "https://judge.yosupo.jp/problem/system_of_linear_equations"

#include <cstdint>
#include <vector>

#include "snippets/linear_algebra/gaussian_elimination.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::vector<uint64_t>> a(n, std::vector<uint64_t>(m));
  for (auto& row : a) {
    for (auto& x : row) in >> x;
  }
  std::vector<uint64_t> b(n);
  for (auto& x : b) in >> x;
  const auto x = LinearEquation(a, b);
  if (x.empty()) {
    out << "-1\n";
    return 0;
  }
  out << x.size() - 1 << '\n';
  for (const auto& v : x) {
    for (int j = 0; j < m; j++) out << v[j] << (j + 1 < m ? ' ' : '\n');
  }
}
