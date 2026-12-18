#pragma once

#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "snippets/data_structure/rollback_union_find.h"


// Minimum spanning arborescence rooted at root, by Tarjan's algorithm in O(M log M). edges[i] =
// {from, to, cost}; the costs are summed in std::common_type_t<T, long long>, long long for int.
// Returns {total cost, parent} with parent[root] = root, or {-1, {}} if some vertex is unreachable
// from root; with negative costs -1 can be a total too, so unreachable iff parent is empty.
template <class T>
std::pair<std::common_type_t<T, long long>, std::vector<int>> DirectedMst(
    int n, int root, const std::vector<std::tuple<int, int, T>>& edges) {
  using Sum = std::common_type_t<T, long long>;
  // The edges into each component, in a leftist heap with lazy addition; node i is edge i.
  const int m = edges.size();
  std::vector<Sum> key(m), lazy(m, 0);
  std::vector<int> left(m, -1), right(m, -1), rank(m, 1);
  auto push = [&](int x) {
    if (left[x] >= 0) lazy[left[x]] += lazy[x];
    if (right[x] >= 0) lazy[right[x]] += lazy[x];
    key[x] += lazy[x];
    lazy[x] = 0;
  };
  auto meld = [&](this auto&& self, int a, int b) -> int {
    if (a < 0 || b < 0) return a < 0 ? b : a;
    push(a), push(b);
    if (key[b] < key[a]) std::swap(a, b);
    right[a] = self(right[a], b);
    if (left[a] < 0 || rank[left[a]] < rank[right[a]]) std::swap(left[a], right[a]);
    rank[a] = right[a] < 0 ? 1 : rank[right[a]] + 1;
    return a;
  };
  std::vector<int> heap(n, -1);
  for (int i = 0; i < m; i++) {
    key[i] = std::get<2>(edges[i]);
    heap[std::get<1>(edges[i])] = meld(heap[std::get<1>(edges[i])], i);
  }
  // From each vertex, walk back along the cheapest edge into the current component, lowering the
  // other edges into it by that cost, until reaching a component visited before. A cycle on the
  // walk becomes one component. path[i] is the i-th component of the walk, chosen[i] its edge.
  RollbackUnionFind uf(n);
  Sum total = 0;
  std::vector<int> seen(n, -1), in(n, -1), path(n), chosen(n), cycle_edges;
  // {component, union-find time before it, its edges cycle_edges[begin, end)}
  std::vector<std::tuple<int, int, int, int>> cycles;
  seen[root] = root;
  for (int s = 0; s < n; s++) {
    int u = s, length = 0;
    while (seen[u] < 0) {
      if (heap[u] < 0) return {-1, {}};
      const int e = heap[u];
      push(e);
      heap[u] = meld(left[e], right[e]);
      if (heap[u] >= 0) lazy[heap[u]] -= key[e];
      total += key[e];
      path[length] = u;
      chosen[length++] = e;
      seen[u] = s;
      u = uf.Find(std::get<0>(edges[e]));
      if (seen[u] == s) {
        const int end = length, time = uf.Time();
        int cycle = -1, w;
        do {
          w = path[--length];
          cycle = meld(cycle, heap[w]);
        } while (uf.Unite(u, w));
        u = uf.Find(u);
        heap[u] = cycle;
        seen[u] = -1;
        const int begin = cycle_edges.size();
        cycle_edges.insert(cycle_edges.end(), chosen.begin() + length, chosen.begin() + end);
        cycles.push_back({u, time, begin, int(cycle_edges.size())});
      }
    }
    // The walk joins the tree: in[c] is the edge into component c.
    for (int i = 0; i < length; i++) {
      in[uf.Find(std::get<1>(edges[chosen[i]]))] = chosen[i];
    }
  }
  // Expand the cycles in reverse: each takes its cycle edges but the one its in-edge replaces.
  for (int i = cycles.size() - 1; i >= 0; i--) {
    const auto [u, time, begin, end] = cycles[i];
    const int in_edge = in[u];
    uf.Rollback(time);
    for (int j = begin; j < end; j++) {
      in[uf.Find(std::get<1>(edges[cycle_edges[j]]))] = cycle_edges[j];
    }
    in[uf.Find(std::get<1>(edges[in_edge]))] = in_edge;
  }
  std::vector<int> parent(n, root);
  for (int v = 0; v < n; v++) if (v != root) parent[v] = std::get<0>(edges[in[v]]);
  return {total, std::move(parent)};
}
