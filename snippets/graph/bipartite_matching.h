#pragma once

#include <algorithm>
#include <utility>
#include <vector>


// Maximum matching of a bipartite graph by Hopcroft-Karp in O(E sqrt(V)): g[l] lists the right
// vertices (int) adjacent to the left vertex l, and r is the number of right vertices.
class BipartiteMatching {
public:
  std::vector<int> left, right;  // the vertex matched with each left / right vertex, or -1
  int size = 0;

  template <class G>
  BipartiteMatching(const G& g, int r) : left(g.size(), -1), right(r, -1), level(g.size()) {
    const int n = g.size();
    std::vector<int> queue(n), it(n), stack(n);
    while (true) {
      // BFS from the free left vertices along alternating paths.
      int tail = 0;
      for (int l = 0; l < n; l++) {
        level[l] = left[l] == -1 ? 0 : -1;
        if (left[l] == -1) queue[tail++] = l;
      }
      bool found = false;
      for (int head = 0; head < tail; head++) {
        const int l = queue[head];
        for (const int v : g[l]) {
          const int next = right[v];
          if (next == -1) {
            found = true;
          } else if (level[next] == -1) {
            level[next] = level[l] + 1;
            queue[tail++] = next;
          }
        }
      }
      if (!found) break;
      // Augmenting paths along increasing levels, by DFS from each free left vertex.
      std::fill(it.begin(), it.end(), 0);
      for (int s = 0; s < n; s++) {
        if (left[s] != -1) continue;
        int top = 0;
        stack[top++] = s;
        while (top > 0) {
          const int l = stack[top - 1];
          const auto& adj = g[l];
          int& i = it[l];
          for (; i < (int)adj.size(); i++) {
            const int next = right[adj[i]];
            if (next == -1 || level[next] == level[l] + 1) break;
          }
          if (i == (int)adj.size()) {
            level[l] = -1;  // a dead end for the rest of the phase
            top--;
          } else if (right[adj[i]] != -1) {
            stack[top++] = right[adj[i]];
          } else {
            for (int k = 0; k < top; k++) {
              const int u = stack[k], v = g[u][it[u]];
              left[u] = v;
              right[v] = u;
            }
            size++;
            break;
          }
        }
      }
    }
  }

  // {left vertices, right vertices}, each in increasing order.
  using Vertices = std::pair<std::vector<int>, std::vector<int>>;

  // A cover of all the edges by size vertices, and its complement.
  Vertices MinimumVertexCover() const { return Select(false); }
  Vertices MaximumIndependentSet() const { return Select(true); }

private:
  // At the end, level[l] >= 0 iff an alternating path from a free left vertex reaches l.
  std::vector<int> level;

  // The left vertices that such a path reaches and the right ones that none does, which are
  // independent by König's theorem, or the others.
  Vertices Select(bool independent) const {
    Vertices result;
    for (int l = 0; l < (int)left.size(); l++) {
      if ((level[l] >= 0) == independent) result.first.push_back(l);
    }
    for (int v = 0; v < (int)right.size(); v++) {
      if ((right[v] == -1 || level[right[v]] < 0) == independent) result.second.push_back(v);
    }
    return result;
  }
};
