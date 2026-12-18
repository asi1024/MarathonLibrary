#include <gtest/gtest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

#include "snippets/data_structure/static_range_lis.h"

namespace {

// The length of the longest strictly increasing subsequence of a[l, r).
template <class T>
int Lis(const std::vector<T>& a, int l, int r) {
  std::vector<T> tails;
  for (int i = l; i < r; i++) {
    const auto it = std::lower_bound(tails.begin(), tails.end(), a[i]);
    if (it == tails.end()) {
      tails.push_back(a[i]);
    } else {
      *it = a[i];
    }
  }
  return tails.size();
}

template <class T>
void ExpectAllRanges(const std::vector<T>& a) {
  const int n = a.size();
  std::vector<std::pair<int, int>> queries;
  for (int l = 0; l <= n; l++) {
    for (int r = l; r <= n; r++) queries.push_back({l, r});
  }
  const std::vector<int> result = StaticRangeLis(a).Query(queries);
  for (int j = 0; j < (int)queries.size(); j++) {
    const auto [l, r] = queries[j];
    ASSERT_EQ(result[j], Lis(a, l, r)) << "n = " << n << ", [" << l << ", " << r << ")";
  }
}

TEST(StaticRangeLisTest, MatchesBruteForceOnPermutations) {
  std::mt19937 rng(1);
  for (int t = 0; t < 100; t++) {
    std::vector<int> p(rng() % 70);
    std::iota(p.begin(), p.end(), 0);
    std::shuffle(p.begin(), p.end(), rng);
    ExpectAllRanges(p);
  }
}

// Short and long sequences, the latter past the cell-by-cell base case of 32.
TEST(StaticRangeLisTest, MatchesBruteForceWithRepeatedValues) {
  std::mt19937 rng(2);
  for (int t = 0; t < 200; t++) {
    const int n = t < 100 ? rng() % 33 : 33 + rng() % 60, sigma = 1 + rng() % (n + 1);
    std::vector<long long> a(n);
    for (long long& x : a) x = 1000000000000LL * (rng() % sigma);
    ExpectAllRanges(a);
  }
}

TEST(StaticRangeLisTest, MatchesBruteForceOnLongSequencesWithRepeatedValues) {
  std::mt19937 rng(3);
  const int n = 1000;
  std::vector<int> pairs(n), few(n);
  for (int i = 0; i < n; i++) {
    pairs[i] = i / 2;
    few[i] = rng() % 30;
  }
  std::vector<std::pair<int, int>> queries = {{0, n}, {0, 0}, {n, n}};
  for (int j = 0; j < 300; j++) {
    const int l = rng() % (n + 1), r = rng() % (n + 1);
    queries.push_back({std::min(l, r), std::max(l, r)});
  }
  for (const std::vector<int>& a : {pairs, few}) {
    const std::vector<int> result = StaticRangeLis(a).Query(queries);
    for (int j = 0; j < (int)queries.size(); j++) {
      const auto [l, r] = queries[j];
      ASSERT_EQ(result[j], Lis(a, l, r)) << "[" << l << ", " << r << ")";
    }
  }
}

}  // namespace
