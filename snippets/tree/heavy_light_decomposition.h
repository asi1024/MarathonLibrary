#pragma once

#include <utility>
#include <vector>


// Heavy-light decomposition of a tree in O(n), without recursion. Positions number the vertices in
// a preorder that visits the heavy child first, so that a subtree and each heavy path are ranges of
// positions, and a path is O(log n) of them; Lca, Dist and Jump cost O(log n). g[v] lists the
// neighbours of v as int (its children alone also do).
//
// Example: the product of a[v] over a path or a subtree, with the S, op, e of atcoder::segtree.
//
//   HeavyLightDecomposition hld(g, 0);
//   std::vector<S> b(n);
//   for (int v = 0; v < n; v++) b[hld.in[v]] = a[v];
//   atcoder::segtree<S, op, e> seg(b);
//   seg.set(hld.in[v], x);  // a[v] = x
//   S subtree = seg.prod(hld.in[v], hld.out[v]);
//   S path = e();  // from u to v
//   hld.Path(u, v, [&](int l, int r, bool reversed) { path = op(path, seg.prod(l, r)); });
//
// If op is not commutative, take the reversed ranges from a second segtree, whose op swaps its
// arguments. For values on the edges, set each at hld.in of its lower end, and pass true after f.

class HeavyLightDecomposition {
public:
  // For a position: the position of the top of its heavy path, and that of the parent of the top
  // (-1 for the path of the root).
  struct Chain {
    int top, up;
  };

  std::vector<int> parent, in, out, order;  // the subtree of v is [in[v], out[v]); order[in[v]] = v
  std::vector<Chain> chain;

  template <class G>
  HeavyLightDecomposition(const G& g, int root)
      : parent(g.size(), -1), in(g.size()), out(g.size(), 1), order(g.size()), chain(g.size()) {
    const int n = g.size();
    // order holds the BFS order until the last loop, and out[v] the size of the subtree of v until
    // in[v] is known.
    order[0] = root;
    for (int i = 0, k = 1; i < k; i++) {
      const int v = order[i], p = parent[v];
      for (const int u : g[v]) {
        if (u != p) {
          parent[u] = v;
          order[k++] = u;
        }
      }
    }
    std::vector<int> heavy(n, -1);
    for (int i = n - 1; i > 0; i--) {
      const int v = order[i], p = parent[v];
      out[p] += out[v];
      if (heavy[p] < 0 || out[v] > out[heavy[p]]) heavy[p] = v;
    }
    // The children of a vertex are consecutive in BFS order. The heavy one comes right after its
    // parent, the light ones after the subtree of the heavy one; next is where the next one goes.
    chain[0] = {0, -1};
    for (int i = 1, next = 0; i < n; i++) {
      const int v = order[i], p = parent[v];
      if (p != parent[order[i - 1]]) next = in[p] + 1 + out[heavy[p]];
      if (v == heavy[p]) {
        in[v] = in[p] + 1;
        chain[in[v]] = chain[in[p]];
      } else {
        in[v] = next;
        next += out[v];
        chain[in[v]] = {in[v], in[p]};
      }
      out[v] += in[v];
    }
    for (int v = 0; v < n; v++) order[in[v]] = v;
  }

  int Lca(int u, int v) const {
    int a = in[u], b = in[v];
    while (true) {
      if (a < b) std::swap(a, b);
      if (chain[a].top <= b) return order[b];  // b is on the heavy path of a, above it
      a = chain[a].up;
    }
  }

  // Calls f(l, r, reversed) on the ranges [l, r) of positions that make up the path from u to v,
  // in order from u; the path runs through a range from r - 1 down to l if reversed, from l up to
  // r - 1 otherwise. If edge, the LCA is left out: for values on the edges, each at the position
  // of its lower end.
  template <class F>
  void Path(int u, int v, F f, bool edge = false) const {
    // down: the last positions of the ranges on the side of v, from v up.
    int a = in[u], b = in[v], k = 0, down[32];
    while (true) {
      if (a >= b) {
        if (chain[a].top <= b) {
          f(b + edge, a + 1, true);
          break;
        }
        f(chain[a].top, a + 1, true);
        a = chain[a].up;
      } else {
        if (chain[b].top <= a) {
          f(a + edge, b + 1, false);
          break;
        }
        down[k++] = b;  // one per light edge, so at most log2(n)
        b = chain[b].up;
      }
    }
    while (k > 0) {
      const int c = down[--k];
      f(chain[c].top, c + 1, false);
    }
  }

  int Dist(int u, int v) const {
    int d = 0;
    Path(u, v, [&](int l, int r, bool) { d += r - l; }, true);
    return d;
  }

  // The k-th vertex of the path from u to v, u being the 0-th, or -1 if the path is shorter.
  // Jump(v, root, k) is the k-th ancestor of v.
  int Jump(int u, int v, int k) const {
    int w = -1;
    Path(u, v, [&](int l, int r, bool reversed) {
      if (0 <= k && k < r - l) w = order[reversed ? r - 1 - k : l + k];
      k -= r - l;
    });
    return w;
  }
};
