#pragma once

#include <bit>
#include <vector>

#include <atcoder/dsu>


// Union-find whose Unite(a, b, k, f) unites a + i and b + i for all 0 <= i < k, in
// O((n log n + q) α(n)) time in total. uf[j] unites the ranges [x, x + 2^j), and pushes each
// union down to uf[j - 1] as two unions of halves.
class RangeParallelUnionFind {
public:
  std::vector<atcoder::dsu> uf;

  RangeParallelUnionFind(int n) : uf(std::bit_width(unsigned(n)), atcoder::dsu(n)) {}

  inline int Find(int x) { return uf[0].leader(x); }
  inline int Size(int x) { return uf[0].size(x); }
  inline bool Same(int x, int y) { return uf[0].same(x, y); }

  // f(root, child) is called on each union of two sets, child being the root that is no more.
  template <class F>
  void Unite(int a, int b, int k, F f) {
    if (k == 0) return;
    const int j = std::bit_width(unsigned(k)) - 1;
    UniteRanges(j, a, b, f);
    UniteRanges(j, a + k - (1 << j), b + k - (1 << j), f);
  }

  // Unites a + i and b + i for all 0 <= i < 2^j.
  template <class F>
  void UniteRanges(int j, int a, int b, F& f) {
    const int x = uf[j].leader(a), y = uf[j].leader(b);
    if (x == y) return;
    const int root = uf[j].merge(x, y);
    if (j == 0) {
      f(root, x ^ y ^ root);
    } else {
      UniteRanges(j - 1, a, b, f);
      UniteRanges(j - 1, a + (1 << (j - 1)), b + (1 << (j - 1)), f);
    }
  }
};
