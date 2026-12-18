#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <functional>
#include <vector>

#include "snippets/number_theory/divisors.h"

namespace {

using Values = std::vector<uint64_t>;

TEST(DivisorsTest, KnownLists) {
  EXPECT_EQ(Divisors(1), Values({1}));
  EXPECT_EQ(Divisors(12), Values({1, 2, 3, 4, 6, 12}));
  EXPECT_EQ(Divisors(36), Values({1, 2, 3, 4, 6, 9, 12, 18, 36}));
  EXPECT_EQ(Divisors(1000000007), Values({1, 1000000007}));
}

TEST(DivisorsTest, MatchesBruteForce) {
  for (uint64_t n = 1; n <= 2000; n++) {
    Values expected;
    for (uint64_t d = 1; d <= n; d++) {
      if (n % d == 0) expected.push_back(d);
    }
    ASSERT_EQ(Divisors(n), expected) << n;
  }
}

TEST(DivisorsTest, MostDivisors) {
  EXPECT_EQ(Divisors(735134400).size(), 1344u);
  const uint64_t n = 897612484786617600;  // 2^8 3^4 5^2 7^2 11 13 17 19 23 29 31 37
  const Values divisors = Divisors(n);
  EXPECT_EQ(divisors.size(), 103680u);
  // Strictly ascending, so that they are distinct.
  EXPECT_TRUE(std::ranges::is_sorted(divisors, std::less_equal<>()));
  EXPECT_TRUE(std::ranges::all_of(divisors, [&](uint64_t d) { return n % d == 0; }));
}

TEST(DivisorsTest, NearTheTopOfTheRange) {
  const uint64_t p = 4294967291;  // the greatest prime below 2^32
  EXPECT_EQ(Divisors(p * p), Values({1, p, p * p}));
  const Values powers = Divisors(uint64_t(1) << 63);
  ASSERT_EQ(powers.size(), 64u);
  for (int i = 0; i < 64; i++) EXPECT_EQ(powers[i], uint64_t(1) << i);
  const Values divisors = Divisors(UINT64_MAX);  // 3 5 17 257 641 65537 6700417
  EXPECT_EQ(divisors.size(), 128u);
  EXPECT_EQ(divisors.back(), UINT64_MAX);
}

}  // namespace
