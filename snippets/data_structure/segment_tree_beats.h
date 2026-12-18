#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <limits>
#include <vector>


// Range chmin, range chmax, range add and range sum, amortized O(log^2 n) per update.
class SegmentTreeBeats {
public:
  static constexpr int64_t INF = std::numeric_limits<int64_t>::max();

  // max1 > max2 are the two largest distinct values (-INF for none) and max_count the count of
  // max1; the same for the smallest. add, and the clamp into [min1, max1], are still to apply to
  // the children.
  struct Node {
    int64_t max1, max2, min1, min2, sum, add;
    int max_count, min_count;
  };

  int size;
  std::vector<Node> nodes;

  template <class U = int64_t>
  SegmentTreeBeats(const std::vector<U>& v)
      : size(std::bit_ceil(v.size())), nodes(2 * size, {-INF, -INF, INF, INF, 0, 0, 0, 0}) {
    for (int i = 0; i < (int)v.size(); i++) {
      const int64_t x = v[i];
      nodes[size + i] = {x, -INF, x, INF, x, 0, 1, 1};
    }
    for (int k = size - 1; k > 0; k--) Pull(k);
  }

  void Chmin(int l, int r, int64_t x) { Update<CHMIN>(1, 0, size, l, r, x); }
  void Chmax(int l, int r, int64_t x) { Update<CHMAX>(1, 0, size, l, r, x); }
  void Add(int l, int r, int64_t x) { Update<ADD>(1, 0, size, l, r, x); }
  int64_t Sum(int l, int r) { return Sum(1, 0, size, l, r); }

  enum { CHMIN, CHMAX, ADD };

  // The node k over [a, b).
  template <int TYPE>
  void Update(int k, int a, int b, int l, int r, int64_t x) {
    const Node& t = nodes[k];
    if (r <= a || b <= l) return;
    if ((TYPE == CHMIN && t.max1 <= x) || (TYPE == CHMAX && t.min1 >= x)) return;
    if (l <= a && b <= r) {
      if constexpr (TYPE == CHMIN) {
        if (t.max2 < x) return AllChmin(k, x);
      } else if constexpr (TYPE == CHMAX) {
        if (t.min2 > x) return AllChmax(k, x);
      } else {
        return AllAdd(k, x, b - a);
      }
    }
    Push(k, b - a);
    const int m = (a + b) / 2;
    Update<TYPE>(2 * k, a, m, l, r, x);
    Update<TYPE>(2 * k + 1, m, b, l, r, x);
    Pull(k);
  }

  int64_t Sum(int k, int a, int b, int l, int r) {
    if (r <= a || b <= l) return 0;
    if (l <= a && b <= r) return nodes[k].sum;
    Push(k, b - a);
    const int m = (a + b) / 2;
    return Sum(2 * k, a, m, l, r) + Sum(2 * k + 1, m, b, l, r);
  }

  // Needs max2 < x < max1.
  inline void AllChmin(int k, int64_t x) {
    Node& t = nodes[k];
    t.sum += (x - t.max1) * t.max_count;
    if (t.min1 == t.max1) {
      t.min1 = x;
    } else if (t.min2 == t.max1) {
      t.min2 = x;
    }
    t.max1 = x;
  }

  // Needs min1 < x < min2.
  inline void AllChmax(int k, int64_t x) {
    Node& t = nodes[k];
    t.sum += (x - t.min1) * t.min_count;
    if (t.max1 == t.min1) {
      t.max1 = x;
    } else if (t.max2 == t.min1) {
      t.max2 = x;
    }
    t.min1 = x;
  }

  inline void AllAdd(int k, int64_t x, int length) {
    Node& t = nodes[k];
    t.sum += x * length;
    t.add += x;
    t.max1 += x;
    t.min1 += x;
    if (t.max2 != -INF) t.max2 += x;
    if (t.min2 != INF) t.min2 += x;
  }

  inline void Push(int k, int length) {
    Node& t = nodes[k];
    for (int c = 2 * k; c < 2 * k + 2; c++) {
      if (t.add != 0) AllAdd(c, t.add, length / 2);
      if (nodes[c].max1 > t.max1) AllChmin(c, t.max1);
      if (nodes[c].min1 < t.min1) AllChmax(c, t.min1);
    }
    t.add = 0;
  }

  inline void Pull(int k) {
    Node& t = nodes[k];
    const Node& a = nodes[2 * k];
    const Node& b = nodes[2 * k + 1];
    t.sum = a.sum + b.sum;
    t.max1 = std::max(a.max1, b.max1);
    t.max2 = a.max1 == b.max1 ? std::max(a.max2, b.max2)
                              : std::max({a.max2, b.max2, std::min(a.max1, b.max1)});
    t.max_count = (a.max1 == t.max1 ? a.max_count : 0) + (b.max1 == t.max1 ? b.max_count : 0);
    t.min1 = std::min(a.min1, b.min1);
    t.min2 = a.min1 == b.min1 ? std::min(a.min2, b.min2)
                              : std::min({a.min2, b.min2, std::max(a.min1, b.min1)});
    t.min_count = (a.min1 == t.min1 ? a.min_count : 0) + (b.min1 == t.min1 ? b.min_count : 0);
  }
};
