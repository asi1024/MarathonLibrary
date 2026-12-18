#pragma once

#include <algorithm>
#include <utility>
#include <vector>


// A cycle of a directed or undirected graph by DFS in O(n + m). An entry of g[v] is {head, id}; an
// undirected edge is in both lists with the same id. Returns {vertices, edges}, where edges[i] goes
// from vertices[i] to vertices[i + 1] (cyclically), or empty vectors if there is no cycle.
template <class G>
std::pair<std::vector<int>, std::vector<int>> FindCycle(const G& g) {
  const int n = g.size();
  std::vector<decltype(g[0].begin())> next(n);  // the next entry of v to look at
  for (int v = 0; v < n; v++) next[v] = g[v].begin();
  std::vector<int> state(n), in_edge(n, -1), stack;  // state: 0 new, 1 on the stack, 2 done
  for (int root = 0; root < n; root++) {
    if (state[root]) continue;
    state[root] = 1;
    stack = {root};
    while (!stack.empty()) {
      const int v = stack.back();
      if (next[v] == g[v].end()) {
        state[v] = 2;
        stack.pop_back();
        continue;
      }
      const auto [u, id] = *next[v]++;
      if (id == in_edge[v] || state[u] == 2) continue;  // not back along the edge in
      if (state[u] == 0) {
        state[u] = 1;
        in_edge[u] = id;
        stack.push_back(u);
        continue;
      }
      // u is on the stack: the cycle runs along the stack from u and back by id.
      std::vector<int> vertices(std::find(stack.begin(), stack.end(), u), stack.end()), edges;
      for (size_t i = 1; i < vertices.size(); i++) edges.push_back(in_edge[vertices[i]]);
      edges.push_back(id);
      return {vertices, edges};
    }
  }
  return {};
}
