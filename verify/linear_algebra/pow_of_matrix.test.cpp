#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_matrix"

#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/linear_algebra/matrix_product.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  uint64_t k;
  in >> n >> k;
  std::vector<std::vector<uint64_t>> a(n, std::vector<uint64_t>(n));
  for (auto& row : a) {
    for (auto& x : row) in >> x;
  }
  for (const auto& row : MatrixPow(std::move(a), k)) {
    for (int j = 0; j < n; j++) out << row[j] << (j + 1 < n ? ' ' : '\n');
  }
}
