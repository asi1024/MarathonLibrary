#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>


// Immediate dominators from root by Lengauer-Tarjan with path compression, in O(m log n). An entry
// of g[v] is the head of an edge. Returns idom, with idom[root] = root and -1 for the vertices that
// root does not reach.
template <class G>
std::vector<int> DominatorTree(const G& g, int root) {
  const int n = g.size();
  // DFS preorder: vertex[i] is the i-th vertex and parent[i] the number of its parent.
  std::vector<int> order(n, -1), vertex, parent;
  std::vector<std::pair<int, int>> stack{{root, -1}};
  while (!stack.empty()) {
    const auto [v, p] = stack.back();
    stack.pop_back();
    if (order[v] >= 0) continue;
    order[v] = vertex.size();
    vertex.push_back(v);
    parent.push_back(p);
    for (const int u : g[v]) {
      if (order[u] < 0) stack.push_back({u, order[v]});
    }
  }
  // From here on vertices are preorder numbers; pred[start[w], start[w + 1]) are those into w.
  const int k = vertex.size();
  std::vector<int> start(k + 1, 0);
  for (const int v : vertex) {
    for (const int u : g[v]) start[order[u]]++;
  }
  for (int w = 0; w < k; w++) start[w + 1] += start[w];
  std::vector<int> pred(start[k]);
  for (int v = 0; v < k; v++) {
    for (const int u : g[vertex[v]]) pred[--start[order[u]]] = v;
  }
  // anc links each processed vertex to an ancestor (its parent, then higher by path compression).
  // eval(v) is the vertex of least semi on the path from v to the root of its tree; including the
  // root does not change the result.
  std::vector<int> semi(k), anc(k), best(k), idom(k), head(k, -1), next(k), path;
  std::iota(semi.begin(), semi.end(), 0);
  anc = best = semi;
  auto eval = [&](int v) {
    for (int u = v; anc[u] != u; u = anc[u]) path.push_back(u);
    for (; !path.empty(); path.pop_back()) {
      const int u = path.back(), a = anc[u];
      if (semi[best[a]] < semi[best[u]]) best[u] = best[a];
      anc[u] = anc[a];
    }
    return best[v];
  };
  for (int w = k - 1; w > 0; w--) {
    for (int i = start[w]; i < start[w + 1]; i++) semi[w] = std::min(semi[w], semi[eval(pred[i])]);
    next[w] = head[semi[w]], head[semi[w]] = w;  // a list of the vertices of each semi
    const int p = parent[w];
    anc[w] = p;
    for (int v = head[p]; v >= 0; v = next[v]) {
      const int u = eval(v);
      idom[v] = semi[u] < semi[v] ? u : p;  // u stands for idom[u], which is resolved below
    }
    head[p] = -1;
  }
  std::vector<int> result(n, -1);
  result[root] = root;
  for (int w = 1; w < k; w++) {
    if (idom[w] != semi[w]) idom[w] = idom[idom[w]];
    result[vertex[w]] = vertex[idom[w]];
  }
  return result;
}
