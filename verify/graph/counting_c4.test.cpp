#define PROBLEM "https://judge.yosupo.jp/problem/counting_c4"

#include <utility>
#include <vector>

#include "snippets/graph/count_c4.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::pair<int, int>> edges(m);
  for (auto& [u, v] : edges) in >> u >> v;
  const auto count = CountC4(n, edges);
  for (int i = 0; i < m; i++) out << count[i] << (i + 1 == m ? '\n' : ' ');
}
