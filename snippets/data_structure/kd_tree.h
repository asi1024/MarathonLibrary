#pragma once

#include <algorithm>
#include <bit>
#include <climits>
#include <numeric>
#include <utility>
#include <vector>


// A k-d tree with lazy propagation over the points (x, y) given up front, the i-th holding a value
// of S, in O(sqrt n) per rectangle [l, r) x [d, u) and O(log n) per point. The template parameters
// are those of atcoder::lazy_segtree; op must be commutative, as the points have no order.
//
// Example: affine update and sum on a rectangle.
//
//   using mint = atcoder::modint998244353;
//   struct S { mint sum, size; };  // a value; a point is {x, 1}
//   struct F { mint b, c; };       // an update, x -> b * x + c
//   S op(S x, S y) { return {x.sum + y.sum, x.size + y.size}; }
//   S e() { return {0, 0}; }
//   S mapping(F f, S x) { return {f.b * x.sum + f.c * x.size, x.size}; }
//   F composition(F f, F g) { return {f.b * g.b, f.b * g.c + f.c}; }  // f after g
//   F id() { return {1, 0}; }
//
//   // std::vector<std::pair<int, int>> points; std::vector<S> a, e() for a point to add later
//   KDTree<S, op, e, F, mapping, composition, id> t(points, a);
//   t.Set(i, {x, 1});             // the value of points[i]
//   t.Apply(l, d, r, u, {b, c});  // x -> b * x + c on the points in [l, r) x [d, u)
//   mint sum = t.Prod(l, d, r, u).sum;

template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S), F (*composition)(F, F),
          F (*id)()>
class KDTree {
public:
  struct Box {
    int x_min = INT_MAX, x_max = INT_MIN, y_min = INT_MAX, y_max = INT_MIN;
    inline void Extend(const Box& b) {
      x_min = std::min(x_min, b.x_min);
      x_max = std::max(x_max, b.x_max);
      y_min = std::min(y_min, b.y_min);
      y_max = std::max(y_max, b.y_max);
    }
    inline bool Outside(int l, int d, int r, int u) const {
      return x_max < l || r <= x_min || y_max < d || u <= y_min;
    }
    inline bool Inside(int l, int d, int r, int u) const {
      return l <= x_min && x_max < r && d <= y_min && y_max < u;
    }
  };

  // Node k < n has the children 2k and 2k + 1; the leaves n, ..., 2n - 1 hold one point each.
  int n;
  std::vector<int> leaf;  // leaf[i]: the node of point i
  std::vector<Box> box;   // box[k]: the bounding box of the points under node k
  std::vector<S> value;
  std::vector<F> lazy;

  KDTree(const std::vector<std::pair<int, int>>& points)
      : KDTree(points, std::vector<S>(points.size(), e())) {}

  KDTree(const std::vector<std::pair<int, int>>& points, const std::vector<S>& v)
      : n(points.size()), leaf(n), box(std::max(2 * n, 2)), value(2 * n), lazy(n, id()) {
    // Node k takes order[lo[k], lo[k] + size[k]), one point per leaf under it, split by x and y by
    // turns; the left child takes size[2k] of them, which is up to two thirds rather than half.
    std::vector<int> order(n), lo(2 * n), size(2 * n, 1);
    std::iota(order.begin(), order.end(), 0);
    for (int k = n - 1; k >= 1; k--) size[k] = size[2 * k] + size[2 * k + 1];
    for (int k = 1; k < n; k++) {
      const int begin = lo[k], mid = begin + size[2 * k], end = begin + size[k];
      lo[2 * k] = begin;
      lo[2 * k + 1] = mid;
      const bool by_x = std::bit_width(unsigned(k)) & 1;
      const auto less = [&](int i, int j) {
        return by_x ? points[i].first < points[j].first : points[i].second < points[j].second;
      };
      std::nth_element(order.begin() + begin, order.begin() + mid, order.begin() + end, less);
    }
    for (int k = n; k < 2 * n; k++) {
      const int i = order[lo[k]];
      const auto [x, y] = points[i];
      leaf[i] = k;
      box[k] = {x, x, y, y};
      value[k] = v[i];
    }
    for (int k = n - 1; k >= 1; k--) {
      box[k] = box[2 * k];
      box[k].Extend(box[2 * k + 1]);
      Update(k);
    }
  }

  inline void Update(int k) { value[k] = op(value[2 * k], value[2 * k + 1]); }

  inline void AllApply(int k, F f) {
    value[k] = mapping(f, value[k]);
    if (k < n) lazy[k] = composition(f, lazy[k]);
  }

  inline void Push(int k) {
    AllApply(2 * k, lazy[k]);
    AllApply(2 * k + 1, lazy[k]);
    lazy[k] = id();
  }

  void Set(int i, S x) {
    const int k = leaf[i];
    for (int h = std::bit_width(unsigned(k)) - 1; h >= 1; h--) Push(k >> h);
    value[k] = x;
    for (int j = k >> 1; j >= 1; j >>= 1) Update(j);
  }

  S Get(int i) const {
    S x = value[leaf[i]];
    for (int j = leaf[i] >> 1; j >= 1; j >>= 1) x = mapping(lazy[j], x);
    return x;
  }

  // The product over the points in [l, r) x [d, u); f is the lazy of the ancestors of node k.
  S Prod(int l, int d, int r, int u, int k = 1, F f = id()) const {
    if (box[k].Outside(l, d, r, u)) return e();
    if (box[k].Inside(l, d, r, u)) return mapping(f, value[k]);
    f = composition(f, lazy[k]);
    return op(Prod(l, d, r, u, 2 * k, f), Prod(l, d, r, u, 2 * k + 1, f));
  }

  // Applies f to the points in [l, r) x [d, u).
  void Apply(int l, int d, int r, int u, F f, int k = 1) {
    if (box[k].Outside(l, d, r, u)) return;
    if (box[k].Inside(l, d, r, u)) {
      AllApply(k, f);
      return;
    }
    Push(k);
    Apply(l, d, r, u, f, 2 * k);
    Apply(l, d, r, u, f, 2 * k + 1);
    Update(k);
  }
};
