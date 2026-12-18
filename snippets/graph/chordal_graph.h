#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>


// Chordal graph recognition by maximum cardinality search in O(n + m). g is simple and undirected,
// g[v] lists the neighbours of v as int. Returns {true, a perfect elimination ordering} or
// {false, an induced cycle of length at least 4}.
template <class G>
std::pair<bool, std::vector<int>> RecognizeChordal(const G& g) {
  const int n = g.size();
  // Visit next an unvisited vertex with the most visited neighbours; if g is chordal, the reverse
  // order is a perfect elimination ordering. bucket[w] holds the vertices that had weight w.
  std::vector<int> order, pos(n, -1), weight(n);
  std::vector<std::vector<int>> bucket(n + 1);
  bucket[0].resize(n);
  std::iota(bucket[0].begin(), bucket[0].end(), 0);
  for (int w = 0; (int)order.size() < n;) {
    if (bucket[w].empty()) {
      w--;
      continue;
    }
    const int v = bucket[w].back();
    bucket[w].pop_back();
    if (pos[v] >= 0 || weight[v] != w) continue;
    pos[v] = order.size();
    order.push_back(v);
    for (const int u : g[v]) {
      if (pos[u] >= 0) continue;
      bucket[++weight[u]].push_back(u);
      w = std::max(w, weight[u]);
    }
  }
  // The ordering works iff for each v, its last visited earlier neighbour parent[v] is adjacent
  // to the other earlier neighbours (Tarjan, Yannakakis). Find the first v where it fails.
  std::vector<int> parent(n, -1), mark(n, -1);
  for (int v = 0; v < n; v++) {
    for (const int u : g[v]) {
      if (pos[u] < pos[v] && (parent[v] < 0 || pos[u] > pos[parent[v]])) parent[v] = u;
    }
  }
  int x = -1, y = -1;  // y is an earlier neighbour of x not adjacent to parent[x]
  for (const int w : order) {
    mark[w] = w;
    for (const int u : g[w]) mark[u] = w;
    for (const int u : g[w]) {
      if (pos[u] > pos[w] && mark[parent[u]] != w && (x < 0 || pos[u] < pos[x])) {
        x = u;
        y = w;
      }
    }
  }
  if (x < 0) {
    std::reverse(order.begin(), order.end());
    return {true, order};
  }
  // A shortest path from y to z avoiding x and its other neighbours closes an induced cycle. It
  // exists for the first failing x, by the way the search chooses vertices.
  const int z = parent[x];
  std::vector<int> from(n, -1), queue = {y};
  for (const int u : g[x]) from[u] = x;  // blocked
  from[x] = x;
  from[y] = y;
  from[z] = -1;
  for (int i = 0; from[z] < 0; i++) {
    const int v = queue[i];
    for (const int u : g[v]) {
      if (from[u] >= 0) continue;
      from[u] = v;
      queue.push_back(u);
    }
  }
  std::vector<int> cycle = {x};
  for (int v = z; v != y; v = from[v]) cycle.push_back(v);
  cycle.push_back(y);
  return {false, cycle};
}
