#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

#include <atcoder/dsu>
#include <atcoder/internal_scc>


// For each edge (a, b) of a directed graph that gets its edges in order, the first t such that a
// and b are strongly connected once edges 0..t are in, or m if never. O((n + m) log m): divide and
// conquer over time, with the components found so far contracted.
inline std::vector<int> IncrementalScc(int n, const std::vector<std::pair<int, int>>& edges) {
  const int m = edges.size();
  std::vector<int> time(m, m), ids(m), local(n, -1), from(m), to(m), buffer(m);
  std::iota(ids.begin(), ids.end(), 0);
  atcoder::dsu uf(n);  // the components at time lo - 1, as the leaves are reached in order
  // ids[begin, end) are the edges with time in [lo, hi], in increasing order of id.
  auto solve = [&](auto& self, int lo, int hi, int begin, int end) -> void {
    if (begin == end) return;
    if (lo == hi) {
      for (int k = begin; k < end; k++) {
        time[ids[k]] = lo;
        uf.merge(edges[ids[k]].first, edges[ids[k]].second);
      }
      return;
    }
    const int mid = (lo + hi) / 2;
    std::vector<int> vertices;  // the components the edges up to mid touch; v is vertices[local[v]]
    auto id = [&](int v) {
      v = uf.leader(v);
      if (local[v] < 0) {
        local[v] = vertices.size();
        vertices.push_back(v);
      }
      return local[v];
    };
    int middle = begin;  // ids[begin, middle) are at most mid
    for (; middle < end && ids[middle] <= mid; middle++) {
      from[middle] = id(edges[ids[middle]].first);
      to[middle] = id(edges[ids[middle]].second);
    }
    atcoder::internal::scc_graph g(vertices.size());
    for (int k = begin; k < middle; k++) g.add_edge(from[k], to[k]);
    const std::vector<int> scc = g.scc_ids().second;
    for (const int v : vertices) local[v] = -1;
    int left = begin, right = 0;
    for (int k = begin; k < end; k++) {
      if (k < middle && scc[from[k]] == scc[to[k]]) {
        ids[left++] = ids[k];
      } else {
        buffer[right++] = ids[k];
      }
    }
    std::copy(buffer.begin(), buffer.begin() + right, ids.begin() + left);
    self(self, lo, mid, begin, left);
    self(self, mid + 1, hi, left, end);
  };
  solve(solve, 0, m, 0, m);
  return time;
}
