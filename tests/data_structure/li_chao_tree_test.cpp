#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <random>
#include <type_traits>
#include <vector>

#include "snippets/data_structure/li_chao_tree.h"

namespace {

TEST(LiChaoTreeTest, DeducesLongLongFromIntPoints) {
  const std::vector<int> xs = {-1000000000, 0, 1000000000};
  LiChaoTree tree(xs);
  static_assert(std::is_same_v<decltype(tree), LiChaoTree<long long>>);
  tree.AddLine(1000000000, 7);
  EXPECT_EQ(tree.Get(1000000000), 1000000000000000007LL);
  EXPECT_EQ(tree.Get(-1000000000), -999999999999999993LL);
}

TEST(LiChaoTreeTest, TakesPointsOfAnotherType) {
  LiChaoTree<long long> tree(std::vector<int>{3, 1, 2});
  tree.AddLine(-2, 5);
  EXPECT_EQ(tree.Get(3), -1);

  LiChaoTree braced({1, 2, 3});
  static_assert(std::is_same_v<decltype(braced), LiChaoTree<long long>>);
  braced.AddSegment(2, 4, 1, 0);
  EXPECT_EQ(braced.Get(1), braced.INF);
  EXPECT_EQ(braced.Get(2), 2);
}

// Lines and segments against all of them at each point, the maximum by negating a and b.
TEST(LiChaoTreeTest, MatchesBruteForce) {
  constexpr long long INF = LiChaoTree<>::INF;
  struct Segment {
    long long l, r, a, b;
  };
  std::mt19937 rng(1);
  for (int t = 0; t < 300; t++) {
    std::vector<int> xs(rng() % 20);
    for (int& x : xs) x = int(rng() % 41) - 20;
    LiChaoTree min_tree(xs), max_tree(xs);
    std::vector<Segment> segments;
    for (int q = 0; q < 20; q++) {
      const long long a = int(rng() % 21) - 10, b = int(rng() % 201) - 100;
      if (rng() % 2) {
        long long l = int(rng() % 51) - 25, r = int(rng() % 51) - 25;
        if (l > r) std::swap(l, r);
        min_tree.AddSegment(l, r, a, b);
        max_tree.AddSegment(l, r, -a, -b);
        segments.push_back({l, r, a, b});
      } else {
        min_tree.AddLine(a, b);
        max_tree.AddLine(-a, -b);
        segments.push_back({-INF, INF, a, b});
      }
      for (int x : xs) {
        long long lo = INF, hi = -INF;
        for (const auto& [l, r, a, b] : segments) {
          if (l <= x && x < r) {
            lo = std::min(lo, a * x + b);
            hi = std::max(hi, a * x + b);
          }
        }
        ASSERT_EQ(min_tree.Get(x), lo) << "x = " << x;
        ASSERT_EQ(-max_tree.Get(x), hi) << "x = " << x;
      }
    }
  }
}

}  // namespace
