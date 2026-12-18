#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_subtree_sum"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/euler_tour_tree.h"
#include "verify/common/fast_io.h"

// No subtree apply here, so the lazy is a dummy.
long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }
long long mapping(bool, long long x) { return x; }
bool composition(bool, bool) { return false; }
bool id() { return false; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> a(n);
  for (auto& x : a) in >> x;
  std::vector<std::pair<int, int>> edges(2 * (n - 1));
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    in >> u >> v;
    edges[2 * i] = {u, v};
    edges[2 * i + 1] = {v, u};
  }
  EulerTourTree<long long, op, e, bool, mapping, composition, id> ett(a, CsrGraph<int>(n, edges));
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t == 0) {
      int u, v, w, x;
      in >> u >> v >> w >> x;
      ett.Cut(u, v);
      ett.Link(w, x);
    } else if (t == 1) {
      int p;
      long long x;
      in >> p >> x;
      ett.Set(p, ett.Get(p) + x);
    } else {
      int v, p;
      in >> v >> p;
      out << ett.SubtreeProd(v, p) << '\n';
    }
  }
}
