#pragma once

#include <utility>
#include <vector>


// A forest under Link and Cut with the product of the values on a path, in amortized O(log n) per
// operation. op need not be commutative.
//
// Example: path sum.
//
//   using S = long long;
//   S op(S x, S y) { return x + y; }
//   S e() { return 0; }
//
//   LinkCutTree<S, op, e> t(a);    // std::vector<S> a; no edges yet
//   t.Link(u, v);                  // u and v are in different trees
//   t.Cut(u, v);                   // the edge (u, v) exists
//   t.Set(v, x);                   // a[v] = x
//   long long sum = t.Prod(u, v);  // over the path from u to v

template <class S, S (*op)(S, S), S (*e)()>
class LinkCutTree {
public:
  // A splay tree per preferred path, in order from the root of the tree; parent is the path-parent
  // at the root of a splay tree. prod is over the subtree in order, rev_prod in reverse; reversed
  // is still to apply to the children.
  struct Node {
    int left, right, parent;
    bool reversed;
    S value, prod, rev_prod;
  };

  std::vector<Node> nodes;  // vertex v is nodes[v + 1]; nodes[0] is the empty tree

  LinkCutTree(int n) : LinkCutTree(std::vector<S>(n, e())) {}
  LinkCutTree(const std::vector<S>& v) : nodes(v.size() + 1, {0, 0, 0, false, e(), e(), e()}) {
    for (int i = 0; i < (int)v.size(); i++) nodes[i + 1] = {0, 0, 0, false, v[i], v[i], v[i]};
  }

  // u and v are in different trees.
  void Link(int u, int v) {
    Evert(u + 1);
    nodes[u + 1].parent = v + 1;
  }

  // The edge (u, v) is in the forest.
  void Cut(int u, int v) {
    Path(u + 1, v + 1);
    nodes[v + 1].left = nodes[u + 1].parent = 0;
    Pull(v + 1);
  }

  bool Connected(int u, int v) { return Path(u + 1, v + 1); }

  // The product over the path from u to v, or e() if they are not connected.
  S Prod(int u, int v) { return Path(u + 1, v + 1) ? nodes[v + 1].prod : e(); }

  S Get(int v) const { return nodes[v + 1].value; }

  void Set(int v, const S& x) {
    Splay(v + 1);
    nodes[v + 1].value = x;
    Pull(v + 1);
  }

  // The rest is on nodes, not vertices.

  // Whether x and y are connected; then the splay tree of y is the path from x to y.
  bool Path(int x, int y) {
    Evert(x);
    Expose(y);
    return x == y || nodes[x].parent != 0;
  }

  // x becomes the root of its tree.
  void Evert(int x) {
    Expose(x);
    Flip(x);
  }

  // The path from the root to x becomes preferred, with x at the root of its splay tree.
  void Expose(int x) {
    for (int y = x, last = 0; y != 0; last = y, y = nodes[y].parent) {
      Splay(y);
      nodes[y].right = last;
      Pull(y);
    }
    Splay(x);
  }

  inline bool IsRoot(int x) const {
    const Node& p = nodes[nodes[x].parent];
    return p.left != x && p.right != x;
  }

  // Pushing on the way up is enough: a reversal still above only mirrors the subtree it reaches.
  void Splay(int x) {
    Push(x);
    while (!IsRoot(x)) {
      const int p = nodes[x].parent;
      if (IsRoot(p)) {
        Push(p);
        Push(x);
      } else {
        const int g = nodes[p].parent;
        Push(g);
        Push(p);
        Push(x);
        Rotate((nodes[g].left == p) == (nodes[p].left == x) ? p : x);
      }
      Rotate(x);
    }
  }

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
    Pull(x);
  }

  inline void Flip(int x) {
    Node& t = nodes[x];
    std::swap(t.left, t.right);
    std::swap(t.prod, t.rev_prod);
    t.reversed ^= 1;
  }

  inline void Push(int x) {
    if (nodes[x].reversed) {
      Flip(nodes[x].left);
      Flip(nodes[x].right);
      nodes[x].reversed = false;
    }
  }

  inline void Pull(int x) {
    Node& t = nodes[x];
    t.prod = op(op(nodes[t.left].prod, t.value), nodes[t.right].prod);
    t.rev_prod = op(op(nodes[t.right].rev_prod, t.value), nodes[t.left].rev_prod);
  }
};
