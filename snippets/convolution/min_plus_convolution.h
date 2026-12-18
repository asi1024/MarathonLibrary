#pragma once

#include <algorithm>
#include <bit>
#include <limits>
#include <vector>


// c[k] = min of a[i] + b[j] over i + j = k, for a and b of size n and m >= 1 and c of size
// n + m - 1. T must hold the sums. For max instead of min, negate a, b and c: a concave a or b
// becomes convex, and a convex one concave.

// For convex a and b, in O(n + m): from a[0] + b[0], the steps of a and b in increasing order.
template <class T>
std::vector<T> MinPlusConvolutionConvexConvex(const std::vector<T>& a, const std::vector<T>& b) {
  const int n = a.size(), m = b.size();
  std::vector<T> c(n + m - 1);
  for (int i = 0, j = 0, k = 0; k < n + m - 1; k++) {
    c[k] = a[i] + b[j];
    if (j == m - 1 || (i < n - 1 && a[i + 1] + b[j] < a[i] + b[j + 1])) {
      i++;
    } else {
      j++;
    }
  }
  return c;
}

// For convex a, in O((n + m) log(n + m)) by monotone minima: the leftmost optimal j does not
// decrease in k. Rows k with k + 1 an odd multiple of step search between the rows k +- step.
template <class T>
std::vector<T> MinPlusConvolutionConvexArbitrary(const std::vector<T>& a,
                                                 const std::vector<T>& b) {
  const int n = a.size(), m = b.size(), len = n + m - 1;
  std::vector<T> c(len);
  std::vector<int> opt(len);
  for (int step = std::bit_floor(unsigned(len)); step > 0; step /= 2) {
    for (int k = step - 1; k < len; k += 2 * step) {
      const int lo = std::max(k >= step ? opt[k - step] : 0, k - n + 1);
      const int hi = std::min(k + step < len ? opt[k + step] : m - 1, k);
      int best = lo;
      T min = a[k - lo] + b[lo];
      for (int j = lo + 1; j <= hi; j++) {
        const T x = a[k - j] + b[j];
        if (x < min) best = j, min = x;
      }
      opt[k] = best, c[k] = min;
    }
  }
  return c;
}

// For concave a, in O((n + m) log n). Cut j into blocks of length n: for each k, half(0) takes
// the j of its own block up to k, and half on reversed a, b and c those of the previous block.
// Within a block f_j(k) = b[j] + a[k - j] is defined from j on and f_j - f_j' (j < j') does not
// increase: a newer j wins first, then an older one for good. So the winners over the coming k
// form a stack, newest on top, each with the end of its run.
template <class T>
std::vector<T> MinPlusConvolutionConcaveArbitrary(std::vector<T> a, std::vector<T> b) {
  const int n = a.size(), m = b.size(), len = n + m - 1;
  std::vector<int> js(n), till(n);
  // Blocks start at s mod n; max() where k has no j in its block.
  auto half = [&](int s) {
    std::vector<T> c(len, std::numeric_limits<T>::max());
    auto f = [&](int j, int k) { return a[k - j] + b[j]; };
    for (int start = s % n - n; start < m; start += n) {
      const int end = start + n;
      int t = 0;
      for (int k = std::max(start, 0); k < end; k++) {
        if (t > 0 && till[t - 1] <= k) t--;
        if (k < m) {
          // Push k with the end lo of its run, unless it never wins.
          int lo = t > 0 ? k : end;
          while (t > 0) {
            const int top = js[t - 1], hi = till[t - 1] - 1;
            if (f(k, hi) < f(top, hi)) {  // k wins over the whole run of top
              lo = hi + 1, t--;
              continue;
            }
            // The first point in [lo, hi] where top wins, often lo itself.
            for (int r = f(top, lo) <= f(k, lo) ? lo : hi; lo < r;) {
              const int mid = (lo + r) / 2;
              if (f(top, mid) <= f(k, mid)) {
                r = mid;
              } else {
                lo = mid + 1;
              }
            }
            break;
          }
          if (lo > k) js[t] = k, till[t] = lo, t++;
        }
        if (t > 0) c[k] = f(js[t - 1], k);
      }
    }
    return c;
  };
  std::vector<T> c = half(0);
  std::ranges::reverse(a);
  std::ranges::reverse(b);
  const std::vector<T> d = half(m);
  for (int k = 0; k < len; k++) c[k] = std::min(c[k], d[len - 1 - k]);
  return c;
}
