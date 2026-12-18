#define PROBLEM "https://judge.yosupo.jp/problem/st_numbering"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/st_numbering.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int tests;
  in >> tests;
  while (tests--) {
    int n, m, s, t;
    in >> n >> m >> s >> t;
    std::vector<std::pair<int, int>> edges(2 * m);
    for (int i = 0; i < m; i++) {
      int a, b;
      in >> a >> b;
      edges[2 * i] = {a, b};
      edges[2 * i + 1] = {b, a};
    }
    const std::vector<int> number = StNumbering(CsrGraph<int>(n, edges), s, t);
    if (number.empty()) {
      out << "No\n";
      continue;
    }
    out << "Yes\n";
    for (int v = 0; v < n; v++) out << number[v] << (v + 1 < n ? ' ' : '\n');
  }
}
