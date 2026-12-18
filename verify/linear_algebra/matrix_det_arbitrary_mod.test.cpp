#define PROBLEM "https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod"

#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/linear_algebra/determinant_arbitrary_mod.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  uint32_t m;
  in >> n >> m;
  std::vector<std::vector<uint64_t>> a(n, std::vector<uint64_t>(n));
  for (auto& row : a) {
    for (auto& x : row) in >> x;
  }
  out << DeterminantArbitraryMod(std::move(a), m) << '\n';
}
