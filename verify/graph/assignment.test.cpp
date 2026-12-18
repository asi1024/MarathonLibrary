#define PROBLEM "https://judge.yosupo.jp/problem/assignment"

#include <vector>

#include "snippets/graph/hungarian.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::vector<long long>> a(n, std::vector<long long>(n));
  for (auto& row : a) {
    for (auto& x : row) in >> x;
  }
  const auto [cost, p] = Hungarian(a);
  out << cost << '\n';
  for (int i = 0; i < n; i++) out << p[i] << " \n"[i == n - 1];
}
