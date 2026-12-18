#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

#include "snippets/data_structure/sortable_segment_tree.h"

namespace {

// x -> a x + b modulo 2^64, composed first to last: not commutative.
struct Affine {
  uint64_t a, b;
  bool operator==(const Affine&) const = default;
};
Affine op(Affine f, Affine g) { return {f.a * g.a, f.b * g.a + g.b}; }
Affine e() { return {1, 0}; }

using Tree = SortableSegmentTree<Affine, op, e>;

TEST(SortableSegmentTreeTest, MatchesBruteForce) {
  std::mt19937_64 rng(1);
  for (int t = 0; t < 200; t++) {
    const int n = 1 + rng() % 20, k = n + rng() % 20;
    // Keys distinct among the elements at any time; those set free go back to the pool.
    std::vector<int> pool(k);
    std::iota(pool.begin(), pool.end(), 0);
    std::shuffle(pool.begin(), pool.end(), rng);
    std::vector<std::pair<int, Affine>> a(n);  // {key, value}
    std::vector<int> keys(n);
    std::vector<Affine> values(n);
    for (int i = 0; i < n; i++) {
      keys[i] = pool.back();
      pool.pop_back();
      values[i] = {rng(), rng()};
      a[i] = {keys[i], values[i]};
    }
    Tree tree(k, keys, values);
    for (int q = 0; q < 50; q++) {
      int l = rng() % (n + 1), r = rng() % (n + 1);
      if (l > r) std::swap(l, r);
      switch (rng() % 3) {
        case 0: {
          const int i = rng() % n;
          pool.push_back(a[i].first);
          const int j = rng() % pool.size();
          a[i].first = pool[j];
          pool.erase(pool.begin() + j);
          a[i].second = {rng(), rng()};
          tree.Set(i, a[i].first, a[i].second);
          break;
        }
        case 1: {
          const bool descend = rng() % 2;
          std::sort(a.begin() + l, a.begin() + r, [&](const auto& x, const auto& y) {
            return descend ? x.first > y.first : x.first < y.first;
          });
          tree.Sort(l, r, descend);
          break;
        }
        default: {
          Affine expected = e();
          for (int i = l; i < r; i++) expected = op(expected, a[i].second);
          ASSERT_EQ(tree.Prod(l, r), expected);
        }
      }
    }
  }
}

// Repeated values sort by the ranks of (value, j), j numbering the keys as given.
TEST(SortableSegmentTreeTest, RanksRepeatedKeysApart) {
  const std::vector<int> given = {3, 1, 3, 1, 2};  // the 4 initial keys, then 2 for Set
  std::vector<std::pair<int, int>> pairs;
  for (int j = 0; j < (int)given.size(); j++) pairs.push_back({given[j], j});
  std::sort(pairs.begin(), pairs.end());
  std::vector<int> rank(given.size());
  for (int r = 0; r < (int)pairs.size(); r++) rank[pairs[r].second] = r;

  std::vector<Affine> values;
  for (uint64_t i = 0; i < 4; i++) values.push_back({i + 2, i});
  Tree tree(given.size(), {rank[0], rank[1], rank[2], rank[3]}, values);
  tree.Set(0, rank[4], {7, 7});  // value 2 in place of the first 3
  tree.Sort(0, 4);               // 1 (j = 1), 1 (j = 3), 2 (j = 4), 3 (j = 2)
  EXPECT_EQ(tree.Prod(0, 4), op(op(op(values[1], values[3]), {7, 7}), values[2]));
}

}  // namespace
