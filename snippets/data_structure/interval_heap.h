#pragma once

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>


// Double-ended priority queue. Node i holds data[2i] <= data[2i + 1] (the last node may hold
// data[2i] alone), and its interval contains those of its children, nodes 2i + 1 and 2i + 2.
template <typename T>
class IntervalHeap {
public:
  std::vector<T> data;

  inline bool empty() const { return data.empty(); }
  inline int size() const { return data.size(); }
  inline void clear() { data.clear(); }
  inline const T& min() const { assert(!empty()); return data[0]; }
  inline const T& max() const { assert(!empty()); return data[size() > 1]; }

  void push(T x) {
    int k = size();
    data.push_back(x);
    bool to_min;
    if (k % 2 == 1) {
      to_min = x < data[k - 1];
      if (to_min) {
        data[k] = data[k - 1];
        k--;
      }
    } else {
      to_min = k > 0 && x < data[(k / 2 - 1) & ~1];
    }
    // The parent of node k / 2 holds data[(k / 2 - 1) & ~1] and data[(k / 2 - 1) | 1].
    if (to_min) {
      for (int p; k > 0 && x < data[p = (k / 2 - 1) & ~1]; k = p) data[k] = data[p];
    } else {
      for (int p; k > 1 && data[p = (k / 2 - 1) | 1] < x; k = p) data[k] = data[p];
    }
    data[k] = x;
  }

  T pop_min() {
    assert(!empty());
    const T result = data[0];
    T x = data.back();
    data.pop_back();
    const int n = size();
    if (n == 0) return result;
    int i = 0;  // x goes to data[2i] or below
    while (true) {
      if (2 * i + 1 < n && data[2 * i + 1] < x) std::swap(x, data[2 * i + 1]);
      int c = 4 * i + 2;
      if (c >= n) break;
      if (c + 2 < n && data[c + 2] < data[c]) c += 2;
      if (!(data[c] < x)) break;
      data[2 * i] = data[c];
      i = c / 2;
    }
    data[2 * i] = x;
    return result;
  }

  T pop_max() {
    assert(!empty());
    if (size() <= 2) {
      const T result = data.back();
      data.pop_back();
      return result;
    }
    const T result = data[1];
    T x = data.back();
    data.pop_back();
    const int n = size();
    int k = 1;  // x goes to data[k] or below
    while (true) {
      if (x < data[k - 1]) std::swap(x, data[k - 1]);
      if (2 * k >= n) break;
      // The max of each child, or its only element if it is the last node and holds one.
      int c = std::min(2 * k + 1, n - 1);
      const int d = std::min(2 * k + 3, n - 1);
      if (2 * k + 2 < n && data[c] < data[d]) c = d;
      if (!(x < data[c])) break;
      data[k] = data[c];
      k = c;
      if (k % 2 == 0) break;  // the last node, which holds x alone
    }
    data[k] = x;
    return result;
  }
};
