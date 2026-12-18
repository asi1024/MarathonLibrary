#pragma once

#include <vector>


// Each version is the index of its root, and no operation changes an existing version.
//
// Example: range affine and range sum, with the arguments of atcoder::lazy_segtree.
//
//   using mint = atcoder::modint998244353;
//   struct S { mint sum, len; };  // a value; an element is {x, 1}
//   struct F { mint b, c; };      // an update, x -> b * x + c
//   S op(S x, S y) { return {x.sum + y.sum, x.len + y.len}; }
//   S e() { return {0, 0}; }
//   S mapping(F f, S x) { return {f.b * x.sum + f.c * x.len, x.len}; }
//   F composition(F f, F g) { return {f.b * g.b, f.b * g.c + f.c}; }  // f after g
//   F id() { return {1, 0}; }
//
//   PersistentLazySegmentTree<S, op, e, F, mapping, composition, id> seg;
//   int v0 = seg.Build(a);                 // std::vector<S> a
//   int v1 = seg.Apply(v0, l, r, {b, c});  // v0 with a[i] = b * a[i] + c for i in [l, r)
//   int v2 = seg.Copy(v1, v0, l, r);       // v1 with [l, r) taken from v0
//   mint sum = seg.Prod(v1, l, r).sum;     // a[l] + ... + a[r - 1] in v1

template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S), F (*composition)(F, F),
          F (*id)()>
class PersistentLazySegmentTree {
public:
  // lazy is still to apply to the children; prod already includes it.
  struct Node {
    int left, right;
    S prod;
    F lazy;
  };

  int n = 0;
  std::vector<Node> nodes;

  // Returns a new version holding v; all versions must have the same size.
  int Build(const std::vector<S>& v) {
    n = v.size();
    return n == 0 ? NewNode(0, 0, e()) : Build(0, n, v);
  }

  S Prod(int t, int l, int r) const { return Prod(t, 0, n, l, r, id()); }

  // Returns a new version: t with f applied on [l, r).
  int Apply(int t, int l, int r, const F& f) { return Paste(t, t, 0, n, l, r, f, id(), id()); }

  // Returns a new version: t with [l, r) replaced by that of s.
  int Copy(int t, int s, int l, int r) { return Paste(t, s, 0, n, l, r, id(), id(), id()); }

  int Build(int a, int b, const std::vector<S>& v) {
    if (b - a == 1) return NewNode(0, 0, v[a]);
    const int m = (a + b) / 2;
    const int x = Build(a, m, v), y = Build(m, b, v);
    return NewNode(x, y, op(nodes[x].prod, nodes[y].prod));
  }

  int NewNode(int left, int right, const S& prod, const F& lazy = id()) {
    nodes.push_back({left, right, prod, lazy});
    return nodes.size() - 1;
  }

  // The node t over [a, b) has g still to apply from above.
  S Prod(int t, int a, int b, int l, int r, const F& g) const {
    if (r <= a || b <= l) return e();
    if (l <= a && b <= r) return mapping(g, nodes[t].prod);
    const int m = (a + b) / 2;
    const F h = composition(g, nodes[t].lazy);
    return op(Prod(nodes[t].left, a, m, l, r, h), Prod(nodes[t].right, m, b, l, r, h));
  }

  // A new node over [a, b): t outside [l, r) and s with f applied inside, where gt and gs are
  // still to apply to t and s from above.
  int Paste(int t, int s, int a, int b, int l, int r, const F& f, const F& gt, const F& gs) {
    if (r <= a || b <= l) {
      return NewNode(nodes[t].left, nodes[t].right, mapping(gt, nodes[t].prod),
                     composition(gt, nodes[t].lazy));
    }
    if (l <= a && b <= r) {
      const F g = composition(f, gs);
      return NewNode(nodes[s].left, nodes[s].right, mapping(g, nodes[s].prod),
                     composition(g, nodes[s].lazy));
    }
    const int m = (a + b) / 2;
    const F ht = composition(gt, nodes[t].lazy), hs = composition(gs, nodes[s].lazy);
    const int x = Paste(nodes[t].left, nodes[s].left, a, m, l, r, f, ht, hs);
    const int y = Paste(nodes[t].right, nodes[s].right, m, b, l, r, f, ht, hs);
    return NewNode(x, y, op(nodes[x].prod, nodes[y].prod));
  }
};
