#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <random>
#include <type_traits>
#include <vector>

#include "snippets/graph/hungarian.h"

namespace {

using Matrix = std::vector<std::vector<int>>;

static_assert(std::is_same_v<decltype(Hungarian(Matrix{}).first), long long>);
static_assert(
    std::is_same_v<decltype(Hungarian(std::vector<std::vector<double>>{}).first), double>);

// The least cost of rows i.. to the columns not in used.
long long BruteForce(const Matrix& a, int i, std::vector<char>& used) {
  if (i == (int)a.size()) return 0;
  long long best = std::numeric_limits<long long>::max();
  for (int j = 0; j < (int)a[0].size(); j++) {
    if (used[j]) continue;
    used[j] = true;
    best = std::min(best, a[i][j] + BruteForce(a, i + 1, used));
    used[j] = false;
  }
  return best;
}

TEST(HungarianTest, NoRows) {
  const auto [cost, p] = Hungarian(Matrix{});
  EXPECT_EQ(cost, 0);
  EXPECT_TRUE(p.empty());
}

TEST(HungarianTest, IntCostsAddUpInLongLong) {
  const Matrix a(3, std::vector<int>(4, 1000000000));
  EXPECT_EQ(Hungarian(a).first, 3000000000LL);
}

TEST(HungarianTest, MoreRowsThanColumnsFailsAnAssert) {
  EXPECT_DEATH(Hungarian(Matrix(2, std::vector<int>(1))), "");
}

// Costs near the ends of int, both signs, n <= m.
TEST(HungarianTest, MatchesBruteForceOnRandomMatrices) {
  std::mt19937 rng(1);
  std::uniform_int_distribution<int> value(-2000000000, 2000000000);
  for (int t = 0; t < 2000; t++) {
    const int m = 1 + rng() % 6, n = 1 + rng() % m;
    Matrix a(n, std::vector<int>(m));
    for (auto& row : a) {
      for (auto& x : row) x = t % 2 ? value(rng) : rng() % 5;
    }
    std::vector<char> used(m);
    const long long best = BruteForce(a, 0, used);
    const auto [cost, p] = Hungarian(a);
    EXPECT_EQ(cost, best);
    ASSERT_EQ((int)p.size(), n);
    long long sum = 0;
    for (int i = 0; i < n; i++) {
      ASSERT_TRUE(0 <= p[i] && p[i] < m);
      EXPECT_FALSE(used[p[i]]);
      used[p[i]] = true;
      sum += a[i][p[i]];
    }
    EXPECT_EQ(sum, best);
  }
}

}  // namespace
