#pragma once

#include <algorithm>
#include <vector>

#include <atcoder/fenwicktree>

#include "snippets/tree/centroid_decomposition.h"


// Values on the vertices of a tree over contours, the vertices at distance [l, r) from a vertex p,
// in O(log^2 n) per operation, for either of two uses, not mixed:
// - point add and contour sum: Add(v, x) and Sum(p, l, r);
// - contour add and point get: Add(p, l, r, x) and Get(v).
// g[v] lists the neighbours of v as int. For each centroid c, inner[c] holds the values on its
// component by their distance from c, and outer[c] by their distance from parent[c]: seen from a
// vertex of the component, inner[parent[c]] has them at the wrong distance, and outer[c] takes
// them out.
template <class T = long long>
class ContourFenwickTree {
public:
  CentroidDecomposition cd;
  std::vector<int> len;  // the length of inner[c] and outer[c], more than any distance they hold
  std::vector<atcoder::fenwick_tree<T>> inner, outer;

  template <class G>
  ContourFenwickTree(const G& g) : cd(g), len(g.size(), 1) {
    const int n = g.size();
    for (int v = 0; v < n; v++) {
      const auto a = cd.Ancestors(v);
      for (int k = 0; k < (int)a.size(); k++) {
        int& l = len[a[k].first];
        l = std::max(l, a[k].second + 1);
        if (k > 0) l = std::max(l, a[k - 1].second + 1);
      }
    }
    inner.reserve(n), outer.reserve(n);
    for (int c = 0; c < n; c++) inner.emplace_back(len[c]), outer.emplace_back(len[c]);
  }

  void Add(int v, T x) {
    const auto a = cd.Ancestors(v);
    for (int k = 0; k < (int)a.size(); k++) {
      inner[a[k].first].add(a[k].second, x);
      if (k > 0) outer[a[k].first].add(a[k - 1].second, x);
    }
  }

  // The sum over the vertices at distance less than r from p.
  T Sum(int p, int r) {
    const auto a = cd.Ancestors(p);
    T sum = 0;
    for (int k = 0; k < (int)a.size(); k++) {
      const int c = a[k].first;
      sum += inner[c].sum(0, std::clamp(r - a[k].second, 0, len[c]));
      if (k > 0) sum -= outer[c].sum(0, std::clamp(r - a[k - 1].second, 0, len[c]));
    }
    return sum;
  }

  inline T Sum(int p, int l, int r) { return Sum(p, r) - Sum(p, l); }

  // Adds x to the vertices at distance at least l from p.
  void AddSuffix(int p, int l, T x) {
    const auto a = cd.Ancestors(p);
    for (int k = 0; k < (int)a.size(); k++) {
      const int c = a[k].first, i = l - a[k].second, j = k > 0 ? l - a[k - 1].second : len[c];
      if (i < len[c]) inner[c].add(std::max(i, 0), x);
      if (j < len[c]) outer[c].add(std::max(j, 0), x);
    }
  }

  inline void Add(int p, int l, int r, T x) {
    AddSuffix(p, l, x);
    AddSuffix(p, r, -x);
  }

  T Get(int v) {
    const auto a = cd.Ancestors(v);
    T sum = 0;
    for (int k = 0; k < (int)a.size(); k++) {
      sum += inner[a[k].first].sum(0, a[k].second + 1);
      if (k > 0) sum -= outer[a[k].first].sum(0, a[k - 1].second + 1);
    }
    return sum;
  }
};
