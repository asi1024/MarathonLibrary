#define PROBLEM "https://judge.yosupo.jp/problem/chordal_graph_recognition"

#include <utility>
#include <vector>

#include "snippets/graph/chordal_graph.h"
#include "snippets/graph/csr_graph.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<std::pair<int, int>> edges;
  for (int i = 0; i < m; i++) {
    int a, b;
    in >> a >> b;
    edges.push_back({a, b});
    edges.push_back({b, a});
  }
  const auto [chordal, vertices] = RecognizeChordal(CsrGraph<>(n, edges));
  if (chordal) {
    out << "YES\n";
  } else {
    out << "NO\n" << vertices.size() << '\n';
  }
  for (const int v : vertices) out << v << ' ';
  out << '\n';
}
