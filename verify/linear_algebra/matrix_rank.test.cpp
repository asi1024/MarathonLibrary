#define PROBLEM "https://judge.yosupo.jp/problem/matrix_rank"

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
  out << MatrixRank(a) << '\n';
}
