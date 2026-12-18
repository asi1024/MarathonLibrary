#define PROBLEM "https://judge.yosupo.jp/problem/matrix_product"

#include <cstdint>
#include <vector>

#include "snippets/linear_algebra/matrix_product.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m, k;
  in >> n >> m >> k;
  std::vector<std::vector<uint64_t>> a(n, std::vector<uint64_t>(m));
  std::vector<std::vector<uint64_t>> b(m, std::vector<uint64_t>(k));
  for (auto& row : a) {
    for (auto& x : row) in >> x;
  }
  for (auto& row : b) {
    for (auto& x : row) in >> x;
  }
  for (const auto& row : MatrixProduct(a, b)) {
    for (int j = 0; j < k; j++) out << row[j] << (j + 1 < k ? ' ' : '\n');
  }
}
