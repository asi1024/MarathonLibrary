#define PROBLEM "https://judge.yosupo.jp/problem/adjugate_matrix"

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
  for (const auto& row : Adjugate(a)) {
    for (int j = 0; j < n; j++) out << row[j] << (j + 1 < n ? ' ' : '\n');
  }
}
