#define PROBLEM "https://judge.yosupo.jp/problem/inverse_matrix"

#include <cstdint>
#include <vector>

#include "snippets/linear_algebra/gaussian_elimination.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::vector<uint64_t>> a(n, std::vector<uint64_t>(n));
  for (auto& row : a) {
    for (auto& x : row) in >> x;
  }
  const auto b = MatrixInverse(a);
  if (b.empty()) {
    out << "-1\n";
    return 0;
  }
  for (const auto& row : b) {
    for (int j = 0; j < n; j++) out << row[j] << (j + 1 < n ? ' ' : '\n');
  }
}
