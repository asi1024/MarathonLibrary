#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

#include "snippets/data_structure/wavelet_matrix.h"

namespace {

TEST(WaveletMatrixTest, DeducesLongLongFromIntWeights) {
  const std::vector<int> ids = {2, 0, 1}, a = {2000000000, 2000000000, 2000000000};
  WaveletMatrix wm(ids, a);
  static_assert(std::is_same_v<decltype(wm), WaveletMatrix<long long>>);
  EXPECT_EQ(wm.RangeFreq(0, 3, 3), std::make_pair(3, 6000000000LL));
}

TEST(WaveletMatrixTest, DeducesLongLongWithoutWeights) {
  WaveletMatrix wm(std::vector<int>{2, 0, 1});
  static_assert(std::is_same_v<decltype(wm), WaveletMatrix<long long>>);
  EXPECT_EQ(wm.Kth(0, 3, 2), 2);
  EXPECT_EQ(wm.RangeFreq(0, 3, 2), std::make_pair(2, 0LL));
}

// Kth and RangeFreq over every range against sorting it, across several blocks of 32.
TEST(WaveletMatrixTest, MatchesBruteForce) {
  std::mt19937 rng(1);
  for (int t = 0; t < 30; t++) {
    const int n = rng() % 80, sigma = 1 + rng() % 40;
    std::vector<int> v(n), w(n);
    for (int& x : v) x = rng() % sigma;
    for (int& x : w) x = int(rng() % 2000000001) - 1000000000;
    const WaveletMatrix wm(v, w);
    for (int l = 0; l <= n; l++) {
      for (int r = l; r <= n; r++) {
        std::vector<int> sorted(v.begin() + l, v.begin() + r);
        std::sort(sorted.begin(), sorted.end());
        for (int k = 0; k < r - l; k++) ASSERT_EQ(wm.Kth(l, r, k), sorted[k]);
        const int upper = int(rng() % (sigma + 4)) - 2;
        int count = 0;
        long long sum = 0;
        for (int i = l; i < r; i++) {
          if (v[i] < upper) {
            count++;
            sum += w[i];
          }
        }
        ASSERT_EQ(wm.RangeFreq(l, r, upper), std::make_pair(count, sum));
      }
    }
  }
}

}  // namespace
