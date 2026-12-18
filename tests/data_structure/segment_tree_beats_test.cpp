#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <random>
#include <vector>

#include "snippets/data_structure/segment_tree_beats.h"

namespace {

// int64_t is long on some platforms and long long on others: both, and int, are taken.
TEST(SegmentTreeBeatsTest, TakesAnyIntegerVector) {
  SegmentTreeBeats a(std::vector<long>{1, 2, 3});
  SegmentTreeBeats b(std::vector<long long>{1, 2, 3});
  SegmentTreeBeats c(std::vector<int>{1, 2, 3});
  SegmentTreeBeats d(std::vector<int64_t>{1, 2, 3});
  SegmentTreeBeats e({1, 2, 3});
  for (SegmentTreeBeats* tree : {&a, &b, &c, &d, &e}) EXPECT_EQ(tree->Sum(0, 3), 6);
}

TEST(SegmentTreeBeatsTest, MatchesBruteForce) {
  std::mt19937 rng(1);
  for (int t = 0; t < 200; t++) {
    const int n = 1 + rng() % 20;
    std::vector<long long> a(n);
    for (long long& x : a) x = int(rng() % 2001) - 1000;
    SegmentTreeBeats tree(a);
    for (int q = 0; q < 50; q++) {
      int l = rng() % (n + 1), r = rng() % (n + 1);
      if (l > r) std::swap(l, r);
      const long long x = int(rng() % 2001) - 1000;
      switch (rng() % 4) {
        case 0:
          tree.Chmin(l, r, x);
          for (int i = l; i < r; i++) a[i] = std::min(a[i], x);
          break;
        case 1:
          tree.Chmax(l, r, x);
          for (int i = l; i < r; i++) a[i] = std::max(a[i], x);
          break;
        case 2:
          tree.Add(l, r, x);
          for (int i = l; i < r; i++) a[i] += x;
          break;
        default:
          long long sum = 0;
          for (int i = l; i < r; i++) sum += a[i];
          ASSERT_EQ(tree.Sum(l, r), sum);
      }
    }
  }
}

}  // namespace
