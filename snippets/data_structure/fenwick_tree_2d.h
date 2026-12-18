#pragma once

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>


// A 2D Fenwick tree over the points (x, y) given up front, in O(log^2 n) per operation, for either
// of two uses, not mixed:
// - point add and rectangle sum: the points are those to Add at, and Sum takes any rectangle;
// - rectangle add and point get: the points are those to Get at, and Add takes any rectangle.
template <class T = long long, class C = int>
class FenwickTree2D {
public:
  int n;
  std::vector<C> xs, ys;  // ys[start[i], start[i + 1]): the y in node i of the x, sorted
  std::vector<int> start;
  std::vector<T> data;

  FenwickTree2D(std::vector<std::pair<C, C>> points) {
    std::ranges::sort(points, {}, &std::pair<C, C>::second);
    for (auto& [x, y] : points) xs.push_back(x);
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    n = xs.size();
    std::vector<std::vector<C>> lists(n);
    for (auto& [x, y] : points) {
      for (int i = XIndex(x); i < n; i |= i + 1) {
        if (lists[i].empty() || lists[i].back() != y) lists[i].push_back(y);
      }
    }
    start.assign(n + 1, 0);
    for (int i = 0; i < n; i++) {
      ys.insert(ys.end(), lists[i].begin(), lists[i].end());
      start[i + 1] = ys.size();
    }
    data.assign(ys.size(), T(0));
  }

  // The number of values less than v in the sorted [first, first + len), without branches.
  static inline int LowerBound(const C* first, int len, C v) {
    int index = 0;
    for (; len > 0; len /= 2) {
      if (first[index + len / 2] < v) index += len - len / 2;
    }
    return index;
  }
  inline int XIndex(C x) const { return LowerBound(xs.data(), n, x); }
  inline int YIndex(int i, C y) const {
    return LowerBound(ys.data() + start[i], start[i + 1] - start[i], y);
  }

  // Whether point Add and Get at (x, y) are exact, as they are at each of the points.
  bool Exact(C x, C y) const {
    const int i = XIndex(x);
    if (i == n || xs[i] != x) return false;
    const int j = start[i] + YIndex(i, y);
    return j < start[i + 1] && ys[j] == y;
  }

  // Adds w at (x, y), which must be one of the points.
  void Add(C x, C y, T w) {
    assert(Exact(x, y));
    for (int i = XIndex(x); i < n; i |= i + 1) {
      const int s = start[i], m = start[i + 1] - s;
      for (int j = YIndex(i, y); j < m; j |= j + 1) data[s + j] += w;
    }
  }

  // The sum over x' < x and y' < y.
  T Sum(C x, C y) const {
    T sum = 0;
    for (int i = XIndex(x); i > 0; i &= i - 1) {
      const int s = start[i - 1];
      for (int j = YIndex(i - 1, y); j > 0; j &= j - 1) sum += data[s + j - 1];
    }
    return sum;
  }

  // The sum over [l, r) x [d, u).
  inline T Sum(C l, C d, C r, C u) const { return Sum(r, u) - Sum(l, u) - Sum(r, d) + Sum(l, d); }

  // Adds w over x' < x and y' < y.
  void AddPrefix(C x, C y, T w) {
    for (int i = XIndex(x); i > 0; i &= i - 1) {
      const int s = start[i - 1];
      for (int j = YIndex(i - 1, y); j > 0; j &= j - 1) data[s + j - 1] += w;
    }
  }

  // Adds w over [l, r) x [d, u).
  inline void Add(C l, C d, C r, C u, T w) {
    AddPrefix(r, u, w);
    AddPrefix(l, u, -w);
    AddPrefix(r, d, -w);
    AddPrefix(l, d, w);
  }

  // The value at (x, y), which must be one of the points.
  T Get(C x, C y) const {
    assert(Exact(x, y));
    T sum = 0;
    for (int i = XIndex(x); i < n; i |= i + 1) {
      const int s = start[i], m = start[i + 1] - s;
      for (int j = YIndex(i, y); j < m; j |= j + 1) sum += data[s + j];
    }
    return sum;
  }
};
