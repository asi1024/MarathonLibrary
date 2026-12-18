#pragma once

#include <algorithm>
#include <limits>
#include <vector>


// Maximum weight matching of an undirected graph (not necessarily of maximum size) by the
// primal-dual blossom algorithm on an adjacency matrix, in O(V^3) time and O(V^2) memory.
// Edges of weight <= 0 are ignored. Solve() returns the weight; Mate(v) is the partner of v or -1.
template <class T>
class GeneralWeightedMatching {
public:
  struct Edge {
    int u, v;
    T w;  // 0: no edge
  };
  // Inside, the vertices are 1..n and the blossoms n+1..nx, with 0 for none. g[x * size + y] is
  // the best edge between them, lab[x] twice the dual of x, top[x] the outermost blossom of x and
  // from[b * (n + 1) + v] the child of b that holds the vertex v.
  int n, size, nx, stamp = 0;
  std::vector<Edge> g;
  std::vector<T> lab;
  std::vector<int> mate, slack, top, pa, from, label, vis, queue;  // label 0: even, 1: odd, -1
  std::vector<std::vector<int>> flower;  // the children of a blossom, the base first, in a cycle

  GeneralWeightedMatching(int n)
      : n(n), size(2 * n + 1), g(size * size), lab(size), mate(size), slack(size), top(size),
        pa(size), from(size * (n + 1)), label(size), vis(size), flower(size) {
    for (int u = 1; u <= n; u++) {
      for (int v = 1; v <= n; v++) g[u * size + v] = {u, v, 0};
    }
  }

  void AddEdge(int u, int v, T w) {
    w = std::max(w, g[(u + 1) * size + v + 1].w);
    g[(u + 1) * size + v + 1].w = g[(v + 1) * size + u + 1].w = w;
  }

  inline int Mate(int v) const { return mate[v + 1] - 1; }

  T Solve() {
    nx = n;
    T w_max = 0;
    for (int u = 0; u <= n; u++) top[u] = u, mate[u] = 0, flower[u].clear();
    for (int u = 1; u <= n; u++) {
      for (int v = 1; v <= n; v++) {
        from[u * (n + 1) + v] = u == v ? u : 0;
        w_max = std::max(w_max, g[u * size + v].w);
      }
    }
    std::fill(lab.begin() + 1, lab.begin() + n + 1, w_max);
    while (Stage()) {}
    T total = 0;
    for (int u = 1; u <= n; u++) {
      if (mate[u] && mate[u] < u) total += g[u * size + mate[u]].w;
    }
    return total;
  }

private:
  inline Edge& E(int x, int y) { return g[x * size + y]; }
  inline T Delta(const Edge& e) const { return lab[e.u] + lab[e.v] - e.w * 2; }

  inline void UpdateSlack(int u, int x) {
    if (!slack[x] || Delta(E(u, x)) < Delta(E(slack[x], x))) slack[x] = u;
  }

  void SetSlack(int x) {
    slack[x] = 0;
    for (int u = 1; u <= n; u++) {
      if (E(u, x).w > 0 && top[u] != x && label[top[u]] == 0) UpdateSlack(u, x);
    }
  }

  void Push(int x) {
    if (x <= n) {
      queue.push_back(x);
    } else {
      for (const int y : flower[x]) Push(y);
    }
  }

  void SetTop(int x, int b) {
    top[x] = b;
    if (x > n) for (const int y : flower[x]) SetTop(y, b);
  }

  // Orients flower[b] so that its child xr is reached from the base by an even path; returns
  // the index of xr.
  int EvenPath(int b, int xr) {
    std::vector<int>& f = flower[b];
    const int pr = std::find(f.begin(), f.end(), xr) - f.begin();
    if (pr % 2 == 0) return pr;
    std::reverse(f.begin() + 1, f.end());
    return f.size() - pr;
  }

  // Matches x (a vertex or a blossom) along its best edge to y, rematching inside blossoms.
  void SetMatch(int x, int y) {
    const Edge e = E(x, y);
    mate[x] = e.v;
    if (x <= n) return;
    const int xr = from[x * (n + 1) + e.u], pr = EvenPath(x, xr);
    std::vector<int>& f = flower[x];
    for (int i = 0; i < pr; i++) SetMatch(f[i], f[i ^ 1]);
    SetMatch(xr, y);
    std::rotate(f.begin(), f.begin() + pr, f.end());
  }

  void Augment(int u, int v) {
    while (true) {
      const int xnv = top[mate[u]];
      SetMatch(u, v);
      if (!xnv) return;
      SetMatch(xnv, top[pa[xnv]]);
      u = top[pa[xnv]], v = xnv;
    }
  }

  int Lca(int u, int v) {
    for (stamp++; u || v; std::swap(u, v)) {
      if (u == 0) continue;
      if (vis[u] == stamp) return u;
      vis[u] = stamp;
      u = top[mate[u]];
      if (u) u = top[pa[u]];
    }
    return 0;
  }

  void AddBlossom(int u, int lca, int v) {
    int b = n + 1;
    while (b <= nx && top[b]) b++;
    if (b > nx) nx++;
    lab[b] = 0, label[b] = 0;
    mate[b] = mate[lca];
    std::vector<int>& f = flower[b];
    f.assign(1, lca);
    for (int x = u, y; x != lca; x = top[pa[y]]) {
      f.push_back(x), f.push_back(y = top[mate[x]]), Push(y);
    }
    std::reverse(f.begin() + 1, f.end());
    for (int x = v, y; x != lca; x = top[pa[y]]) {
      f.push_back(x), f.push_back(y = top[mate[x]]), Push(y);
    }
    SetTop(b, b);
    for (int x = 1; x <= nx; x++) E(b, x).w = E(x, b).w = 0;
    std::fill(from.begin() + b * (n + 1), from.begin() + (b + 1) * (n + 1), 0);
    for (const int xs : f) {
      for (int x = 1; x <= nx; x++) {
        const Edge& e = E(xs, x);
        if (e.w > 0 && (E(b, x).w == 0 || Delta(e) < Delta(E(b, x)))) {
          E(b, x) = e, E(x, b) = E(x, xs);
        }
      }
      for (int x = 1; x <= n; x++) {
        if (from[xs * (n + 1) + x]) from[b * (n + 1) + x] = xs;
      }
    }
    SetSlack(b);
  }

  // Expands an odd blossom b of dual 0.
  void ExpandBlossom(int b) {
    for (const int x : flower[b]) SetTop(x, x);
    const int xr = from[b * (n + 1) + E(b, pa[b]).u], pr = EvenPath(b, xr);
    const std::vector<int>& f = flower[b];
    for (int i = 0; i < pr; i += 2) {
      const int xs = f[i], xns = f[i + 1];
      pa[xs] = E(xns, xs).u;
      label[xs] = 1, label[xns] = 0;
      slack[xs] = 0, SetSlack(xns);
      Push(xns);
    }
    label[xr] = 1, pa[xr] = pa[b];
    for (int i = pr + 1; i < (int)f.size(); i++) label[f[i]] = -1, SetSlack(f[i]);
    top[b] = 0;
  }

  // Grows the forest by a tight edge e from an even blossom; returns true on augmentation.
  bool OnFoundEdge(const Edge& e) {
    const int u = top[e.u], v = top[e.v];
    if (label[v] == -1) {
      pa[v] = e.u, label[v] = 1;
      const int nu = top[mate[v]];
      slack[v] = slack[nu] = 0;
      label[nu] = 0, Push(nu);
    } else if (label[v] == 0) {
      const int lca = Lca(u, v);
      if (!lca) return Augment(u, v), Augment(v, u), true;
      AddBlossom(u, lca, v);
    }
    return false;
  }

  // Grows a forest from every free vertex until an augmentation (true) or until no augmenting
  // path increases the weight (false).
  bool Stage() {
    std::fill(label.begin() + 1, label.begin() + nx + 1, -1);
    std::fill(slack.begin() + 1, slack.begin() + nx + 1, 0);
    queue.clear();
    for (int x = 1; x <= nx; x++) {
      if (top[x] == x && !mate[x]) pa[x] = 0, label[x] = 0, Push(x);
    }
    if (queue.empty()) return false;
    while (true) {
      for (int head = 0; head < (int)queue.size(); head++) {
        const int u = queue[head];
        if (label[top[u]] == 1) continue;
        for (int v = 1; v <= n; v++) {
          const Edge& e = E(u, v);
          if (e.w > 0 && top[u] != top[v]) {
            if (Delta(e) == 0) {
              if (OnFoundEdge(e)) return true;
            } else {
              UpdateSlack(u, top[v]);
            }
          }
        }
      }
      T d = std::numeric_limits<T>::max();
      for (int b = n + 1; b <= nx; b++) {
        if (top[b] == b && label[b] == 1) d = std::min(d, lab[b] / 2);
      }
      for (int x = 1; x <= nx; x++) {
        if (top[x] != x || !slack[x]) continue;
        if (label[x] == -1) d = std::min(d, Delta(E(slack[x], x)));
        if (label[x] == 0) d = std::min(d, Delta(E(slack[x], x)) / 2);
      }
      for (int u = 1; u <= n; u++) {
        if (label[top[u]] == 0 && lab[u] <= d) return false;  // the free vertices reach dual 0
      }
      for (int u = 1; u <= n; u++) {
        if (label[top[u]] == 0) lab[u] -= d;
        if (label[top[u]] == 1) lab[u] += d;
      }
      for (int b = n + 1; b <= nx; b++) {
        if (top[b] != b) continue;
        if (label[b] == 0) lab[b] += d * 2;
        if (label[b] == 1) lab[b] -= d * 2;
      }
      queue.clear();
      for (int x = 1; x <= nx; x++) {
        if (top[x] == x && slack[x] && top[slack[x]] != x && Delta(E(slack[x], x)) == 0) {
          if (OnFoundEdge(E(slack[x], x))) return true;
        }
      }
      for (int b = n + 1; b <= nx; b++) {
        if (top[b] == b && label[b] == 1 && lab[b] == 0) ExpandBlossom(b);
      }
    }
  }
};
