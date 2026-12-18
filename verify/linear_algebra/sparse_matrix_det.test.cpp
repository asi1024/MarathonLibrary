#define PROBLEM "https://judge.yosupo.jp/problem/sparse_matrix_det"

#include <cstdint>
#include <tuple>
#include <vector>

#include "snippets/linear_algebra/sparse_determinant.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, k;
  in >> n >> k;
  std::vector<std::tuple<int, int, uint64_t>> entries(k);
  for (auto& [a, b, c] : entries) in >> a >> b >> c;
  out << SparseDeterminant(n, entries) << '\n';
}
