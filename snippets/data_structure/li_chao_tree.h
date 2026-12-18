#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>


// The minimum of lines and segments y = ax + b at the x given up front, in O(log n) per query
// and per line, O(log^2 n) per segment. For long long, |ax + b| must fit, e.g. |a|, |x| <= 1e9
// and |b| <= 1e18. For the maximum, add -a and -b in place of a and b, and negate what Get returns.
template <class T = long long>
class LiChaoTree {
public:
  static constexpr T INF = std::numeric_limits<T>::max();

  struct Line {
    T a, b;
    inline T operator()(T x) const { return a * x + b; }
  };

  int n;
  std::vector<T> xs;
  std::vector<Line> lines;  // lines[k]: a line over the range of node k, INF if none

  template <class U = T>
  LiChaoTree(const std::vector<U>& points) : xs(points.begin(), points.end()) {
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    n = std::bit_ceil(std::max<size_t>(xs.size(), 1));
    xs.resize(n, xs.empty() ? T(0) : xs.back());
    lines.assign(2 * n, {T(0), INF});
  }

  inline int Index(T x) const { return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }

  inline void AddLine(T a, T b) { Insert(1, 0, n, {a, b}); }

  // Adds y = ax + b on l <= x < r.
  void AddSegment(T l, T r, T a, T b) {
    int width = 1;
    for (int lo = Index(l) + n, hi = Index(r) + n; lo < hi; lo >>= 1, hi >>= 1, width <<= 1) {
      if (lo & 1) {
        Insert(lo, lo * width - n, (lo + 1) * width - n, {a, b});
        lo++;
      }
      if (hi & 1) {
        hi--;
        Insert(hi, hi * width - n, (hi + 1) * width - n, {a, b});
      }
    }
  }

  // The minimum at x, which must be one of the points; INF if no line covers x.
  T Get(T x) const {
    const int i = Index(x);
    assert(i < n && xs[i] == x);
    T result = INF;
    for (int k = i + n; k > 0; k >>= 1) result = std::min(result, lines[k](x));
    return result;
  }

  // Inserts f into node k, which covers xs[lo, hi).
  void Insert(int k, int lo, int hi, Line f) {
    while (true) {
      Line& g = lines[k];
      const bool left = f(xs[lo]) < g(xs[lo]), right = f(xs[hi - 1]) < g(xs[hi - 1]);
      if (left == right) {
        if (left) g = f;
        return;
      }
      const int mid = (lo + hi) / 2;
      const bool center = f(xs[mid]) < g(xs[mid]);
      if (center) std::swap(f, g);
      if (left != center) {
        k = 2 * k;
        hi = mid;
      } else {
        k = 2 * k + 1;
        lo = mid;
      }
    }
  }
};
