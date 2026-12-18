#define PROBLEM "https://judge.yosupo.jp/problem/matrix_det"

#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/linear_algebra/determinant.h"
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
  out << Determinant(std::move(a)) << '\n';
}
