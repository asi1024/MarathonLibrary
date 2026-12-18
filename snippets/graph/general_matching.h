#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>


// Maximum matching of an undirected graph by Edmonds' blossom algorithm: after a greedy start, an
// alternating BFS tree from each free vertex, with blossoms shrunk in a union-find; O(V^3).
// g[v] lists the neighbours (int) of v, both directions. Returns mate[v], or -1 if v is free.
template <class G>
std::vector<int> GeneralMatching(const G& g) {
  const int n = g.size();
  std::vector<int> mate(n, -1), label(n), link(n), base(n), depth(n), queue(n);
  for (int v = 0; v < n; v++) {
    if (mate[v] != -1) continue;
    for (const int u : g[v]) {
      if (mate[u] == -1 && u != v) {
        mate[v] = u, mate[u] = v;
        break;
      }
    }
  }
  auto find = [&](int v) {
    while (base[v] != v) v = base[v] = base[base[v]];
    return v;
  };
  // Walks from v, an even vertex joined to w, up to the base b of the new blossom: the odd
  // vertices on the way become even, and link[] turns to go round the cycle through {v, w}.
  int tail = 0;
  auto shrink = [&](int v, int w, int b) {
    while (find(v) != b) {
      link[v] = w;
      w = mate[v];
      if (label[w] == 1) label[w] = 0, queue[tail++] = w;
      base[v] = base[w] = b;
      v = link[w];
    }
  };
  for (int root = 0; root < n; root++) {
    if (mate[root] != -1) continue;
    std::fill(label.begin(), label.end(), -1);  // 0: even, 1: odd, -1: not in the tree
    std::iota(base.begin(), base.end(), 0);
    label[root] = depth[root] = 0;
    queue[0] = root;
    tail = 1;
    for (int head = 0; head < tail; head++) {
      const int v = queue[head];
      for (const int u : g[v]) {
        if (label[u] == -1) {
          label[u] = 1;
          link[u] = v;
          depth[u] = depth[v] + 1;
          if (mate[u] == -1) {  // augment along u, v, mate[v], link[mate[v]], ...
            for (int x = u, y = v; y != -1; y = x == -1 ? -1 : link[x]) {
              const int next = mate[y];
              mate[x] = y, mate[y] = x;
              x = next;
            }
            head = tail;
            break;
          }
          label[mate[u]] = 0;
          depth[mate[u]] = depth[u] + 1;
          queue[tail++] = mate[u];
        } else if (label[u] == 0 && find(u) != find(v)) {
          int x = find(u), y = find(v);
          while (x != y) {
            if (depth[x] < depth[y]) std::swap(x, y);
            x = find(link[mate[x]]);
          }
          shrink(u, v, x);
          shrink(v, u, x);
        }
      }
    }
  }
  return mate;
}
