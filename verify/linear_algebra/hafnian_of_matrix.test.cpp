#define PROBLEM "https://judge.yosupo.jp/problem/hafnian_of_matrix"

#include <cstdint>
#include <vector>

#include "snippets/linear_algebra/hafnian.h"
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
  out << Hafnian(a) << '\n';
}
