#pragma once

#include <cstdint>
#include <utility>
#include <vector>


// A sequence with insertion, erasure, range product, range apply and range reverse in expected
// O(log n). Reverse needs a commutative op, as it leaves the products as they are.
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
//   ImplicitTreap<S, op, e, F, mapping, composition, id> t(a);  // std::vector<S> a
//   t.Insert(p, {x, 1});          // before a[p]
//   t.Erase(p);
//   t.Apply(l, r, {b, c});        // a[i] = b * a[i] + c for i in [l, r)
//   t.Reverse(l, r);
//   mint sum = t.Prod(l, r).sum;  // a[l] + ... + a[r - 1]

template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S), F (*composition)(F, F),
          F (*id)()>
class ImplicitTreap {
public:
  // lazy (if has_lazy) and reversed are still to apply to the children; value, prod and the order
  // of left and right already include them.
  struct Node {
    int left, right, size;
    uint32_t priority;
    S value, prod;
    F lazy;
    bool has_lazy, reversed;
  };

  std::vector<Node> nodes;  // nodes[0] is the empty tree.
  int root = 0;
  uint32_t seed = 2463534242;

  ImplicitTreap(const std::vector<S>& v = {}) : nodes{{0, 0, 0, 0, e(), e(), id(), false, false}} {
    nodes.reserve(v.size() + 1);
    for (const S& x : v) root = Merge(root, NewNode(x));
  }

  inline int Size() const { return nodes[root].size; }

  void Insert(int p, const S& x) {
    auto [a, b] = Split(root, p);
    root = Merge(Merge(a, NewNode(x)), b);
  }

  void Erase(int p) {
    auto [a, b] = Split(root, p);
    root = Merge(a, Split(b, 1).second);
  }

  S Prod(int l, int r) { return Prod(root, l, r); }
  void Apply(int l, int r, const F& f) { Apply(root, l, r, f); }

  void Reverse(int l, int r) {
    auto [a, bc] = Split(root, l);
    auto [b, c] = Split(bc, r - l);
    Flip(b);
    root = Merge(Merge(a, b), c);
  }

  // [l, r) of the subtree t.
  S Prod(int t, int l, int r) {
    if (t == 0 || r <= 0 || nodes[t].size <= l) return e();
    if (l <= 0 && nodes[t].size <= r) return nodes[t].prod;
    Push(t);
    const int k = nodes[nodes[t].left].size;
    S s = Prod(nodes[t].left, l, r);
    if (l <= k && k < r) s = op(s, nodes[t].value);
    return op(s, Prod(nodes[t].right, l - k - 1, r - k - 1));
  }

  void Apply(int t, int l, int r, const F& f) {
    if (t == 0 || r <= 0 || nodes[t].size <= l) return;
    if (l <= 0 && nodes[t].size <= r) return AllApply(t, f);
    Push(t);
    const int k = nodes[nodes[t].left].size;
    Apply(nodes[t].left, l, r, f);
    if (l <= k && k < r) nodes[t].value = mapping(f, nodes[t].value);
    Apply(nodes[t].right, l - k - 1, r - k - 1, f);
    Pull(t);
  }

  int NewNode(const S& x) {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    nodes.push_back({0, 0, 1, seed, x, x, id(), false, false});
    return nodes.size() - 1;
  }

  inline void AllApply(int t, const F& f) {
    if (t == 0) return;
    nodes[t].value = mapping(f, nodes[t].value);
    nodes[t].prod = mapping(f, nodes[t].prod);
    nodes[t].lazy = composition(f, nodes[t].lazy);
    nodes[t].has_lazy = true;
  }

  inline void Flip(int t) {
    std::swap(nodes[t].left, nodes[t].right);
    nodes[t].reversed ^= 1;
  }

  inline void Push(int t) {
    Node& node = nodes[t];
    if (node.reversed) {
      Flip(node.left);
      Flip(node.right);
      node.reversed = false;
    }
    if (node.has_lazy) {
      AllApply(node.left, node.lazy);
      AllApply(node.right, node.lazy);
      node.lazy = id();
      node.has_lazy = false;
    }
  }

  inline void Pull(int t) {
    Node& node = nodes[t];
    node.size = nodes[node.left].size + 1 + nodes[node.right].size;
    node.prod = op(op(nodes[node.left].prod, node.value), nodes[node.right].prod);
  }

  // Splits t into the first k elements and the rest.
  std::pair<int, int> Split(int t, int k) {
    if (t == 0) return {0, 0};
    Push(t);
    Node& node = nodes[t];
    if (k <= nodes[node.left].size) {
      auto [a, b] = Split(node.left, k);
      node.left = b;
      Pull(t);
      return {a, t};
    } else {
      auto [a, b] = Split(node.right, k - nodes[node.left].size - 1);
      node.right = a;
      Pull(t);
      return {t, b};
    }
  }

  int Merge(int a, int b) {
    if (a == 0 || b == 0) return a + b;
    if (nodes[a].priority > nodes[b].priority) {
      Push(a);
      nodes[a].right = Merge(nodes[a].right, b);
      Pull(a);
      return a;
    } else {
      Push(b);
      nodes[b].left = Merge(a, nodes[b].left);
      Pull(b);
      return b;
    }
  }
};
