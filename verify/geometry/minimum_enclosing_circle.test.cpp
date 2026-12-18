#define PROBLEM "https://judge.yosupo.jp/problem/minimum_enclosing_circle"

#include <utility>
#include <vector>

#include "snippets/geometry/minimum_enclosing_circle.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::pair<long long, long long>> ps(n);
  for (auto& [x, y] : ps) in >> x >> y;
  const Circle c = MinimumEnclosingCircle(ps);
  for (const auto& [x, y] : ps) out << (c.Side(x, y) == 0 ? '1' : '0');
  out << '\n';
}
