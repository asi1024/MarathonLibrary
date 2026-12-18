#pragma once

#include <bit>
#include <cassert>
#include <vector>

#include <atcoder/segtree>


// A sequence of values with distinct keys in [0, k): sort a range by key, fold a range by op
// and set a point, in O(log n + log k) amortized. Repeated keys can be made distinct as the ranks
// of the pairs (key, j), j numbering all the keys given to the constructor and to Set.
//
// Each run sorted together is a binary trie over the keys with its folds in both orders, so a
// sort merges tries and a cut splits one; seg holds the fold of each run at its start, and Prod
// folds the runs at its ends in part.
//
// Example: range sort and range sum.
//
//   using S = long long;
//   S op(S x, S y) { return x + y; }
//   S e() { return 0; }
//
//   SortableSegmentTree<S, op, e> t(k, keys, a);  // std::vector<int> keys; std::vector<S> a
//   t.Set(i, key, x);
//   t.Sort(l, r);                  // ascending keys; Sort(l, r, true) for descending
//   long long sum = t.Prod(l, r);  // over [l, r) in the current order

template <class S, S (*op)(S, S), S (*e)()>
class SortableSegmentTree {
public:
  struct Node {
    int child[2], count;
    S fold[2];  // in ascending and in descending order of the keys
  };
  struct Run {
    S fold;
    int count;  // of the runs starting here
  };
  static Run RunOp(Run x, Run y) { return {op(x.fold, y.fold), x.count + y.count}; }
  static Run RunE() { return {e(), 0}; }

  int n, bits;
  std::vector<Node> nodes;  // nodes[0] is the empty trie
  std::vector<int> free_nodes;
  std::vector<int> root;         // the trie of the run starting at i
  std::vector<bool> descending;  // and its order
  atcoder::segtree<Run, RunOp, RunE> seg;

  SortableSegmentTree(int k, const std::vector<int>& keys, const std::vector<S>& values)
      : n(keys.size()), bits(std::bit_width(unsigned(k) - 1)), nodes(1, {{0, 0}, 0, {e(), e()}}),
        root(n), descending(n) {
    std::vector<Run> runs(n);
    for (int i = 0; i < n; i++) {
      root[i] = Leaf(keys[i], values[i]);
      runs[i] = {values[i], 1};
    }
    seg = atcoder::segtree<Run, RunOp, RunE>(runs);
  }

  void Set(int i, int key, S value) {
    Cut(i);
    Cut(i + 1);
    Free(root[i]);
    root[i] = Leaf(key, value);
    Update(i);
  }

  S Prod(int l, int r) const {
    if (l == r) return e();
    const int s = Start(l), t = Start(r - 1);
    if (s == t) return Fold(s, l - s, r - s);
    const int u = s + nodes[root[s]].count;
    return op(op(Fold(s, l - s, u - s), seg.prod(u, t).fold), Fold(t, 0, r - t));
  }

  void Sort(int l, int r, bool descend = false) {
    if (l == r) return;
    Cut(l);
    Cut(r);
    for (int s = l + nodes[root[l]].count; s < r;) {
      const int x = root[s], next = s + nodes[x].count;
      seg.set(s, RunE());
      root[l] = Merge(root[l], x);
      s = next;
    }
    descending[l] = descend;
    Update(l);
  }

  // The start of the run at i.
  int Start(int i) const { return seg.min_left(i + 1, [](Run x) { return x.count == 0; }) - 1; }

  // Makes a run start at i.
  void Cut(int i) {
    if (i == n) return;
    const int s = Start(i);
    if (s == i) return;
    const int x = root[s], k = i - s;
    if (descending[s]) {  // [s, i) holds the k largest
      root[s] = Split(x, nodes[x].count - k);
      root[i] = x;
    } else {
      root[i] = Split(x, k);
    }
    descending[i] = descending[s];
    Update(s);
    Update(i);
  }

  void Update(int s) { seg.set(s, {nodes[root[s]].fold[descending[s]], 1}); }

  // The fold of the run starting at s over its positions [a, b).
  S Fold(int s, int a, int b) const {
    const int x = root[s], c = nodes[x].count;
    return descending[s] ? FoldRanks(x, c - b, c - a, 1) : FoldRanks(x, a, b, 0);
  }

  // The fold of the keys of ranks [a, b) in x, in ascending (d = 0) or descending order.
  S FoldRanks(int x, int a, int b, int d) const {
    if (b <= 0 || nodes[x].count <= a) return e();
    if (a <= 0 && nodes[x].count <= b) return nodes[x].fold[d];
    const int l = nodes[x].child[0], lc = nodes[l].count;
    const S p = FoldRanks(l, a, b, d), q = FoldRanks(nodes[x].child[1], a - lc, b - lc, d);
    return d ? op(q, p) : op(p, q);
  }

  int NewNode() {
    if (free_nodes.empty()) {
      nodes.push_back(nodes[0]);
      return nodes.size() - 1;
    }
    const int x = free_nodes.back();
    free_nodes.pop_back();
    nodes[x] = nodes[0];
    return x;
  }

  void Free(int x) {
    if (x == 0) return;
    Free(nodes[x].child[0]);
    Free(nodes[x].child[1]);
    free_nodes.push_back(x);
  }

  void Pull(int x) {
    Node& v = nodes[x];
    const Node& l = nodes[v.child[0]];
    const Node& r = nodes[v.child[1]];
    v.count = l.count + r.count;
    v.fold[0] = op(l.fold[0], r.fold[0]);
    v.fold[1] = op(r.fold[1], l.fold[1]);
  }

  // The trie of one key, from the leaf up.
  int Leaf(int key, S value) {
    int x = NewNode();
    nodes[x] = {{0, 0}, 1, {value, value}};
    for (int d = 0; d < bits; d++) {
      const int y = NewNode();
      nodes[y] = nodes[x];
      nodes[y].child[0] = nodes[y].child[1] = 0;
      nodes[y].child[key >> d & 1] = x;
      x = y;
    }
    return x;
  }

  int Merge(int x, int y) {
    if (x == 0 || y == 0) return x | y;
    assert(nodes[x].child[0] || nodes[x].child[1]);  // not two leaves of the same key
    for (int c = 0; c < 2; c++) nodes[x].child[c] = Merge(nodes[x].child[c], nodes[y].child[c]);
    free_nodes.push_back(y);
    Pull(x);
    return x;
  }

  // Keeps the c smallest keys in x and returns the trie of the rest, for 0 < c < count.
  int Split(int x, int c) {
    const int l = nodes[x].child[0], r = nodes[x].child[1], lc = nodes[l].count, y = NewNode();
    if (c <= lc) {
      const int z = c < lc ? Split(l, c) : 0;
      nodes[y].child[0] = z;
      nodes[y].child[1] = r;
      nodes[x].child[1] = 0;
    } else {
      const int z = Split(r, c - lc);
      nodes[y].child[1] = z;
    }
    Pull(x);
    Pull(y);
    return y;
  }
};
