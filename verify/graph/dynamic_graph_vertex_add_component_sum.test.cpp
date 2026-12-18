#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/data_structure/rollback_union_find.h"
#include "snippets/graph/csr_graph.h"
#include "verify/common/fast_io.h"

// Offline: each edge is put on the O(log q) nodes of a segment tree over time that cover the
// queries it is alive for, and a depth-first search unites them on the way down and undoes them on
// the way up. sum[x] is the sum of a over the subtree of x in the union-find forest.
int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> sum(n);
  for (auto& a : sum) in >> a;
  std::vector<int> type(q), x(q), y(q);
  std::vector<uint64_t> events;  // the edge as u * n + v, then the time, for types 0 and 1
  for (int i = 0; i < q; i++) {
    in >> type[i] >> x[i];
    if (type[i] <= 2) in >> y[i];
    if (type[i] <= 1) {
      const auto [u, v] = std::minmax(x[i], y[i]);
      events.push_back((uint64_t(u) * n + v) << 19 | i);
    }
  }
  std::sort(events.begin(), events.end());
  const int size = std::bit_ceil(unsigned(q));
  std::vector<std::pair<int, std::pair<int, int>>> entries;  // {node, edge}
  for (int k = 0; k < (int)events.size(); k++) {
    // An edge is added at the first of a pair of events and removed at the second, if any.
    const bool removed = k + 1 < (int)events.size() && events[k + 1] >> 19 == events[k] >> 19;
    const int i = events[k] & ((1 << 19) - 1);
    int l = i + size, r = (removed ? int(events[k + 1] & ((1 << 19) - 1)) : q) + size;
    for (; l < r; l >>= 1, r >>= 1) {
      if (l & 1) entries.push_back({l++, {x[i], y[i]}});
      if (r & 1) entries.push_back({--r, {x[i], y[i]}});
    }
    k += removed;
  }
  const CsrGraph<std::pair<int, int>> alive(2 * size, entries);
  RollbackUnionFind uf(n);
  std::vector<int> children;  // the roots made children by the unions, in order
  auto dfs = [&](auto& self, int node) -> void {
    const int time = uf.Time();
    for (const auto& [u, v] : alive[node]) {
      const int a = uf.Find(u), b = uf.Find(v);
      if (!uf.Unite(a, b)) continue;
      const int child = uf.data[a] >= 0 ? a : b;
      sum[uf.data[child]] += sum[child];
      children.push_back(child);
    }
    if (node < size) {
      self(self, 2 * node);
      self(self, 2 * node + 1);
    } else if (const int i = node - size; i < q) {
      if (type[i] == 2) {
        for (int v = x[i]; v >= 0; v = uf.data[v]) sum[v] += y[i];
      } else if (type[i] == 3) {
        out << sum[uf.Find(x[i])] << '\n';
      }
    }
    while (uf.Time() > time) {
      sum[uf.data[children.back()]] -= sum[children.back()];
      children.pop_back();
      uf.Undo();
    }
  };
  dfs(dfs, 1);
}
