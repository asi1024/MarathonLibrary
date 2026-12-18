#define PROBLEM "https://judge.yosupo.jp/problem/pfaffian_of_matrix"

#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/linear_algebra/pfaffian.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::vector<uint64_t>> a(2 * n, std::vector<uint64_t>(2 * n));
  for (auto& row : a) {
    for (auto& x : row) in >> x;
  }
  out << Pfaffian(std::move(a)) << '\n';
}
