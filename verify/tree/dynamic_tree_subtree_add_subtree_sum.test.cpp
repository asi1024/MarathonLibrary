#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum"

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/euler_tour_tree.h"
#include "verify/common/fast_io.h"

struct S {
  long long sum;
  int size;
};

S op(S x, S y) { return {x.sum + y.sum, x.size + y.size}; }
S e() { return {0, 0}; }
S mapping(long long f, S x) { return {x.sum + f * x.size, x.size}; }
long long composition(long long f, long long g) { return f + g; }
long long id() { return 0; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<S> a(n);
  for (auto& [sum, size] : a) {
    in >> sum;
    size = 1;
  }
  std::vector<std::pair<int, int>> edges(2 * (n - 1));
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    in >> u >> v;
    edges[2 * i] = {u, v};
    edges[2 * i + 1] = {v, u};
  }
  EulerTourTree<S, op, e, long long, mapping, composition, id> ett(a, CsrGraph<int>(n, edges));
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t == 0) {
      int u, v, w, x;
      in >> u >> v >> w >> x;
      ett.Cut(u, v);
      ett.Link(w, x);
    } else if (t == 1) {
      int v, p;
      long long x;
      in >> v >> p >> x;
      ett.SubtreeApply(v, p, x);
    } else {
      int v, p;
      in >> v >> p;
      out << ett.SubtreeProd(v, p).sum << '\n';
    }
  }
}
