#define PROBLEM "https://judge.yosupo.jp/problem/scc"

#include <atcoder/scc>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  atcoder::scc_graph g(n);
  for (int i = 0; i < m; i++) {
    int a, b;
    in >> a >> b;
    g.add_edge(a, b);
  }
  const auto groups = g.scc();
  out << groups.size() << '\n';
  for (const auto& group : groups) {
    out << group.size();
    for (const int v : group) out << ' ' << v;
    out << '\n';
  }
}
