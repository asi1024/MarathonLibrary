#pragma once

#include <algorithm>
#include <vector>


// An st-numbering in O(n + m) by Tarjan's algorithm: number[v] is a permutation with s first, t
// last and every other vertex adjacent to one before it and one after it. One exists iff g is
// connected and stays biconnected with an edge s-t added; otherwise returns empty. g[v] lists the
// neighbours of v as int, with no self-loop; s != t, and s-t need not be an edge.
template <class G>
std::vector<int> StNumbering(const G& g, int s, int t) {
  const int n = g.size();
  std::vector<int> ord(n, -1), low(n), parent(n), order = {s, t};
  order.reserve(n);
  // A DFS from s that goes to t first, as if along an edge s-t, and stops on coming back to s.
  // A frame of v: its entries left to scan, its parent until one edge to it has been skipped,
  // and its lowlink so far.
  struct Frame { decltype(g[0].begin()) it, end; int v, skip, low; };
  std::vector<Frame> stack = {{g[t].begin(), g[t].end(), t, -1, 1}};
  ord[s] = 0, ord[t] = 1, parent[t] = s;
  while (!stack.empty()) {
    Frame& f = stack.back();
    if (f.it == f.end) {
      const int v = f.v;
      low[v] = f.low;
      stack.pop_back();
      if (!stack.empty()) stack.back().low = std::min(stack.back().low, low[v]);
      continue;
    }
    const int u = *f.it++;
    if (u == f.skip) {
      f.skip = -1;
    } else if (ord[u] >= 0) {
      f.low = std::min(f.low, ord[u]);
    } else {
      parent[u] = f.v;
      ord[u] = order.size();
      order.push_back(u);
      stack.push_back({g[u].begin(), g[u].end(), u, f.v, ord[u]});
    }
  }
  if (g[s].empty() || (int)order.size() < n) return {};
  for (int i = 2; i < n; i++) {
    if (low[order[i]] >= ord[parent[order[i]]]) return {};
  }
  // The list starts as s, t. In preorder, v goes just before its parent p if order[low[v]] is
  // marked minus (as s is), just after p if plus; p is then marked the other way.
  std::vector<int> before(n), after(n);
  std::vector<bool> plus(n);
  after[s] = t, before[t] = s;
  for (int i = 2; i < n; i++) {
    const int v = order[i], p = parent[v];
    const bool side = plus[order[low[v]]];
    const int a = side ? p : before[p], b = side ? after[p] : p;
    after[a] = v, before[v] = a, after[v] = b, before[b] = v;
    plus[p] = !side;
  }
  std::vector<int> number(n);
  for (int v = s, i = 0; i < n; v = after[v], i++) number[v] = i;
  return number;
}
