#pragma once

#include <algorithm>
#include <utility>
#include <vector>


// DFS preorder and lowlinks of an undirected graph in O(n + m), without recursion. g[v] lists the
// neighbours of v as int; parallel edges and self-loops are allowed. For a non-root v, the tree
// edge (parent[v], v) is a bridge iff low[v] == ord[v]. A non-root p is an articulation point iff
// low[v] >= ord[p] for a child v of p, and a root iff it has two children.
class Lowlink {
public:
  std::vector<int> ord, low, parent, order;  // parent: -1 for a root; order: vertices in preorder

  template <class G>
  Lowlink(const G& g) : ord(g.size(), -1), low(g.size()), parent(g.size(), -1) {
    const int n = g.size();
    // A frame of v: its entries left to scan, its parent until one edge to it has been skipped,
    // and its lowlink so far.
    struct Frame { decltype(g[0].begin()) it, end; int v, skip, low; };
    std::vector<Frame> stack;
    order.reserve(n);
    for (int root = 0; root < n; root++) {
      if (ord[root] >= 0) continue;
      ord[root] = order.size();
      order.push_back(root);
      stack.push_back({g[root].begin(), g[root].end(), root, -1, ord[root]});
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
    }
  }

  // Articulation points

  // In increasing order.
  std::vector<int> ArticulationPoints() const {
    const int n = ord.size();
    std::vector<int> cuts(n), points;  // cuts[v]: how many more components there are without v
    for (int v = 0; v < n; v++) {
      const int p = parent[v];
      if (p < 0) cuts[v]--;
      else if (low[v] >= ord[p]) cuts[p]++;
    }
    for (int v = 0; v < n; v++) {
      if (cuts[v] > 0) points.push_back(v);
    }
    return points;
  }

  // The vertex sets of the biconnected components, which share the articulation points; an isolated
  // vertex forms one on its own.
  std::vector<std::vector<int>> BiconnectedComponents() const {
    const auto [count, ids] = TreeEdgeComponents();
    std::vector<std::vector<int>> groups(count);
    for (const int v : order) {
      if (ids[v] < 0) continue;
      std::vector<int>& group = groups[ids[v]];
      if (group.empty() && parent[v] >= 0) group = {parent[v], v};
      else group.push_back(v);
    }
    return groups;
  }

  // The edge sets of the same components, in the same order, as indices into edges, which lists
  // each edge of g once, as {u, v} either way round, while g holds it in both directions. A
  // self-loop is in none.
  std::vector<std::vector<int>> BiconnectedComponentEdges(
      const std::vector<std::pair<int, int>>& edges) const {
    const auto [count, ids] = TreeEdgeComponents();
    std::vector<std::vector<int>> groups(count);
    for (int i = 0; i < (int)edges.size(); i++) {
      const auto [u, v] = edges[i];
      if (u != v) groups[ids[ord[u] > ord[v] ? u : v]].push_back(i);
    }
    return groups;
  }

  // Bridges

  // Each as {parent[v], v}.
  std::vector<std::pair<int, int>> Bridges() const {
    std::vector<std::pair<int, int>> bridges;
    for (const int v : order) {
      if (parent[v] >= 0 && low[v] == ord[v]) bridges.push_back({parent[v], v});
    }
    return bridges;
  }

  // {count, ids}: ids[v] in [0, count) is the two-edge-connected component of v. An edge {u, v} is
  // a bridge iff ids[u] != ids[v].
  std::pair<int, std::vector<int>> TwoEdgeConnectedComponents() const {
    std::vector<int> ids(ord.size());
    int count = 0;
    for (const int v : order) ids[v] = parent[v] < 0 || low[v] == ord[v] ? count++ : ids[parent[v]];
    return {count, ids};
  }

private:
  // {count, ids}: ids[v] is the biconnected component of the tree edge (parent[v], v), or that of
  // v if isolated, or -1 for any other root.
  std::pair<int, std::vector<int>> TreeEdgeComponents() const {
    const int n = ord.size();
    std::vector<int> ids(n, -1);
    int count = 0;
    for (const int v : order) {
      const int p = parent[v];
      if (p >= 0) ids[v] = low[v] >= ord[p] ? count++ : ids[p];
      else if (ord[v] + 1 == n || parent[order[ord[v] + 1]] != v) ids[v] = count++;
    }
    return {count, ids};
  }
};
