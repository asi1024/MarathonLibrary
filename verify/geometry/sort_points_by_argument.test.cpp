#define PROBLEM "https://judge.yosupo.jp/problem/sort_points_by_argument"

#include <algorithm>
#include <utility>
#include <vector>

#include "snippets/geometry/argument_sort.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::pair<long long, long long>> p(n);
  for (auto& [x, y] : p) in >> x >> y;
  std::sort(p.begin(), p.end(), ArgumentLess());
  for (const auto& [x, y] : p) out << x << ' ' << y << '\n';
}
