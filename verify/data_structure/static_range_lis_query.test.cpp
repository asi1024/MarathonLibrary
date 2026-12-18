#define PROBLEM "https://judge.yosupo.jp/problem/static_range_lis_query"

#include "snippets/data_structure/static_range_lis.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> p(n);
  for (int& x : p) in >> x;
  std::vector<std::pair<int, int>> queries(q);
  for (auto& [l, r] : queries) in >> l >> r;
  for (int x : StaticRangeLis(p).Query(queries)) out << x << '\n';
}
