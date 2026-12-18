#define PROBLEM "https://judge.yosupo.jp/problem/global_minimum_cut_of_dynamic_star_augmented_graph"

#include <algorithm>
#include <tuple>
#include <vector>

#include <atcoder/lazysegtree>

#include "snippets/graph/extreme_set_tree.h"
#include "verify/common/fast_io.h"

long long op(long long x, long long y) { return std::min(x, y); }
long long e() { return 1LL << 62; }
long long mapping(long long f, long long x) { return f + x; }
long long composition(long long f, long long g) { return f + g; }
long long id() { return 0; }

// A cut of H is given by its side X without the new vertex, a nonempty set of vertices of G, and
// weighs cut(X) + a(X); the least is at an extreme set of G, a node of the tree. Changing a[x]
// adds to the nodes on the path from the leaf x to the root: O(log n) heavy path ranges.
int main() {
  FastInput in;
  FastOutput out;
  int n, m, q;
  in >> n >> m >> q;
  std::vector<long long> a(n);
  for (auto& x : a) in >> x;
  std::vector<std::tuple<int, int, long long>> edges;
  for (int i = 0; i < m; i++) {
    int u, v, w;
    in >> u >> v >> w;
    if (w > 0) edges.push_back({u, v, w});
  }
  const ExtremeSetTree<long long> tree(n, edges);
  const std::vector<int>& parent = tree.parent;
  const int k = 2 * n - 1;
  std::vector<int> size(k, 1), heavy(k, -1), head(k), pos(k);
  std::vector<long long> value(tree.cut);
  for (int v = 0; v < n; v++) value[v] += a[v];
  for (int x = 0; x < k - 1; x++) {
    const int p = parent[x];
    size[p] += size[x];
    value[p] += value[x] - tree.cut[x];
    if (heavy[p] == -1 || size[x] > size[heavy[p]]) heavy[p] = x;
  }
  for (int x = k - 1, next = 0; x >= 0; x--) {
    if (x != k - 1 && heavy[parent[x]] == x) continue;
    for (int y = x; y != -1; y = heavy[y]) head[y] = x, pos[y] = next++;
  }
  std::vector<long long> init(k);
  for (int x = 0; x < k; x++) init[pos[x]] = value[x];
  atcoder::lazy_segtree<long long, op, e, long long, mapping, composition, id> seg(init);
  for (int i = 0; i < q; i++) {
    int x, y;
    in >> x >> y;
    const long long delta = y - a[x];
    a[x] = y;
    for (int v = x; v != -1; v = parent[head[v]]) seg.apply(pos[head[v]], pos[v] + 1, delta);
    out << seg.all_prod() << '\n';
  }
}
