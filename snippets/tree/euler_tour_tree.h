#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <utility>
#include <vector>


// A forest under Link and Cut with the product and apply over the subtree of v away from an
// adjacent p, in amortized O(log n) per operation. op is commutative, as a tour is taken from any
// start, and mapping(f, e()) == e().
//
// Example: subtree add and subtree sum, with the arguments of atcoder::lazy_segtree.
//
//   struct S { long long sum; int size; };  // a value; a vertex is {x, 1}
//   using F = long long;                    // an update, x -> x + f
//   S op(S x, S y) { return {x.sum + y.sum, x.size + y.size}; }
//   S e() { return {0, 0}; }
//   S mapping(F f, S x) { return {x.sum + f * x.size, x.size}; }
//   F composition(F f, F g) { return f + g; }
//   F id() { return 0; }
//
//   EulerTourTree<S, op, e, F, mapping, composition, id> t(a);  // std::vector<S> a; no edges yet
//   t.Link(u, v);                             // u and v are in different trees
//   t.Cut(u, v);                              // the edge (u, v) exists
//   t.SubtreeApply(v, p, f);                  // adds f to the subtree of v, p being its parent
//   long long sum = t.SubtreeProd(v, p).sum;  // over the same subtree

template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S), F (*composition)(F, F),
          F (*id)()>
class EulerTourTree {
public:
  // A splay tree per tree of the forest over its Euler tour, a closed walk taken as a cyclic
  // sequence: a node per vertex, at one of its visits, and a node per direction of each edge,
  // holding e(). lazy (if has_lazy) is still to apply to the children.
  struct Node {
    int left, right, parent;
    bool has_lazy;
    S value, prod;
    F lazy;
  };

  std::vector<Node> nodes;  // vertex v is nodes[v + 1]; nodes[0] is the empty tree
  // A hash table by linear probing of {u << 32 | v, the node of u -> v} for the edges with u < v,
  // at most half full; the node of v -> u is the next. Key 0 is a free slot.
  std::vector<std::pair<uint64_t, int>> edges;
  std::vector<int> free_nodes;
  int shift;

  EulerTourTree(const std::vector<S>& v)
      : nodes(3 * v.size() + 1, {0, 0, 0, false, e(), e(), id()}),
        edges(std::bit_ceil(2 * v.size())), shift(64 - std::countr_zero(edges.size())) {
    for (int i = 0; i < (int)v.size(); i++) nodes[i + 1].value = nodes[i + 1].prod = v[i];
    for (int x = v.size() + 1; x < (int)nodes.size(); x += 2) free_nodes.push_back(x);
  }

  // The forest of g, whose entries are int heads with each edge in both directions, in O(n): the
  // tours of a depth-first search as balanced splay trees.
  template <class G>
  EulerTourTree(const std::vector<S>& v, const G& g) : EulerTourTree(v) {
    const int n = v.size();
    std::vector<int> tour, stack;
    std::vector<bool> visited(n);
    auto build = [&](auto& self, int l, int r) -> int {
      if (l == r) return 0;
      const int m = (l + r) / 2;
      Attach(tour[m], self(self, l, m), self(self, m + 1, r));
      return tour[m];
    };
    for (int r = 0; r < n; r++) {
      if (visited[r]) continue;
      visited[r] = true;
      for (stack.push_back(r + 1); !stack.empty();) {
        const int x = stack.back();
        stack.pop_back();
        tour.push_back(x);
        if (x > n) continue;  // the node of an edge
        const int w = x - 1;
        for (const int h : g[w]) {
          if (visited[h]) continue;
          visited[h] = true;
          const int y = NewEdge(w, h);
          stack.insert(stack.end(), {y + (w < h), h + 1, y + (w > h)});  // h -> w, h, w -> h
        }
      }
      build(build, 0, tour.size());
      tour.clear();
    }
  }

  // u and v are in different trees. The tour of v, from v, is put in that of u just before u.
  void Link(int u, int v) {
    const int x = NewEdge(u, v), uv = x + (u > v), vu = x + (u < v);
    const int before_u = SplitLeft(u + 1), before_v = SplitLeft(v + 1);
    Attach(uv, before_u, v + 1);
    Attach(vu, before_v, u + 1);
    Join(uv, vu);
  }

  // The edge (u, v) is in the forest.
  void Cut(int u, int v) {
    const auto [a, b] = Edge(u, v);
    edges[Slot(Key(u, v), Key(u, v))].first = 0;
    free_nodes.push_back(std::min(a, b));
    // The tour is x a y b z or x b y a z: y becomes a tree, and x z the other.
    int x = nodes[a].left, y = nodes[b].left, z = nodes[b].right;
    if (x == b) {
      x = y;
      y = z;
      z = nodes[a].right;
    }
    nodes[x].parent = nodes[y].parent = nodes[z].parent = nodes[b].parent = 0;
    nodes[a].left = nodes[a].right = nodes[b].left = nodes[b].right = 0;
    Join(x, z);
  }

  bool Connected(int u, int v) {
    Splay(u + 1);
    Splay(v + 1);
    return u == v || nodes[u + 1].parent != 0;
  }

  // The edge (v, p) is in the forest.
  S SubtreeProd(int v, int p) {
    const auto [a, b] = Edge(p, v);
    const S s = nodes[nodes[b].left].prod;
    return nodes[a].left == b ? op(s, nodes[nodes[a].right].prod) : s;
  }

  // The edge (v, p) is in the forest.
  void SubtreeApply(int v, int p, const F& f) {
    const auto [a, b] = Edge(p, v);
    AllApply(nodes[b].left, f);
    if (nodes[a].left == b) AllApply(nodes[a].right, f);
    Pull(b);
    Pull(a);
  }

  // The product over the tree of v.
  S TreeProd(int v) {
    Splay(v + 1);
    return nodes[v + 1].prod;
  }

  S Get(int v) {
    Splay(v + 1);
    return nodes[v + 1].value;
  }

  void Set(int v, const S& x) {
    Splay(v + 1);
    nodes[v + 1].value = x;
    Pull(v + 1);
  }

  // The rest is on nodes, not vertices.

  // Puts the edge (u, v) in the table; returns the node of min(u, v) -> max(u, v).
  int NewEdge(int u, int v) {
    const uint64_t key = Key(u, v);
    const int x = free_nodes.back();
    free_nodes.pop_back();
    edges[Slot(key, 0)] = {key, x};
    return x;
  }

  static uint64_t Key(int u, int v) { return uint64_t(std::min(u, v)) << 32 | std::max(u, v); }

  // The first slot from the hash of key that holds target: key, which is in the table, or 0 for a
  // free slot. Cut only frees the slot of an edge, so a free slot does not end the search for key.
  int Slot(uint64_t key, uint64_t target) const {
    int i = key * 0x9e3779b97f4a7c15 >> shift;
    while (edges[i].first != target) i = (i + 1) & (edges.size() - 1);
    return i;
  }

  // The nodes a of p -> v and b of v -> p, splayed with a at the root and b a child of a. The
  // subtree of v is the tour from a to b: left(b), and right(a) too if b is left(a).
  std::pair<int, int> Edge(int p, int v) {
    const int x = edges[Slot(Key(p, v), Key(p, v))].second, a = x + (p > v), b = x + (p < v);
    Splay(a);
    Splay(b, a);
    return {a, b};
  }

  // Splays x and detaches its left subtree, which it returns.
  int SplitLeft(int x) {
    Splay(x);
    const int l = nodes[x].left;
    nodes[x].left = nodes[l].parent = 0;
    Pull(x);
    return l;
  }

  void Attach(int x, int l, int r) {
    nodes[x].left = l;
    nodes[x].right = r;
    nodes[l].parent = nodes[r].parent = x;
    Pull(x);
  }

  // Concatenates the splay trees of the roots l and r.
  void Join(int l, int r) {
    if (l == 0 || r == 0) return;
    while (nodes[l].right != 0) l = nodes[l].right;
    Splay(l);
    nodes[l].right = r;
    nodes[r].parent = l;
    Pull(l);
  }

  // x becomes the root, or a child of goal if goal is the root.
  // Pushing on the way up is enough: a lazy still above covers the same nodes after a rotation.
  void Splay(int x, int goal = 0) {
    Push(x);
    while (nodes[x].parent != goal) {
      const int p = nodes[x].parent, g = nodes[p].parent;
      if (g == goal) {
        Push(p);
        Push(x);
      } else {
        Push(g);
        Push(p);
        Push(x);
        Rotate((nodes[g].left == p) == (nodes[p].left == x) ? p : x);
      }
      Rotate(x);
    }
    Pull(x);
  }

  // Pulls the old parent only; Splay pulls x at the end.
  void Rotate(int x) {
    const int p = nodes[x].parent, g = nodes[p].parent;
    if (nodes[p].left == x) {
      nodes[p].left = nodes[x].right;
      nodes[nodes[x].right].parent = p;
      nodes[x].right = p;
    } else {
      nodes[p].right = nodes[x].left;
      nodes[nodes[x].left].parent = p;
      nodes[x].left = p;
    }
    if (nodes[g].left == p) nodes[g].left = x;
    if (nodes[g].right == p) nodes[g].right = x;
    nodes[p].parent = x;
    nodes[x].parent = g;
    Pull(p);
  }

  inline void AllApply(int x, const F& f) {
    if (x == 0) return;
    Node& t = nodes[x];
    t.value = mapping(f, t.value);
    t.prod = mapping(f, t.prod);
    t.lazy = composition(f, t.lazy);
    t.has_lazy = true;
  }

  inline void Push(int x) {
    Node& t = nodes[x];
    if (t.has_lazy) {
      AllApply(t.left, t.lazy);
      AllApply(t.right, t.lazy);
      t.lazy = id();
      t.has_lazy = false;
    }
  }

  inline void Pull(int x) {
    Node& t = nodes[x];
    t.prod = op(op(nodes[t.left].prod, t.value), nodes[t.right].prod);
  }
};
