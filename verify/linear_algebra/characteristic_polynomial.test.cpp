#define PROBLEM "https://judge.yosupo.jp/problem/characteristic_polynomial"

#include <cstdint>
#include <vector>

#include "snippets/linear_algebra/characteristic_polynomial.h"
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
  const auto p = CharacteristicPolynomial(a);
  for (int i = 0; i <= n; i++) out << p[i] << (i < n ? ' ' : '\n');
}
