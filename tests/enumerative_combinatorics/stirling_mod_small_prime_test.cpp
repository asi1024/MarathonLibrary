#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "snippets/enumerative_combinatorics/stirling_mod_small_prime.h"

namespace {

constexpr int kN = 40, kK = 50;  // the tables cover n < kN and k < kK, so k > n too

TEST(StirlingModSmallPrimeTest, MatchesTheRecurrencesIncludingKGreaterThanN) {
  for (const int p : {2, 3, 5, 7, 11, 13}) {
    // s(n + 1, k) = s(n, k - 1) - n s(n, k) and S(n + 1, k) = S(n, k - 1) + k S(n, k), mod p.
    std::vector<std::vector<int>> s(kN, std::vector<int>(kK)), t = s;
    s[0][0] = t[0][0] = 1;
    for (int n = 0; n + 1 < kN; n++) {
      for (int k = 1; k < kK; k++) {
        s[n + 1][k] = ((s[n][k - 1] - n % p * s[n][k]) % p + p) % p;
        t[n + 1][k] = (t[n][k - 1] + k % p * t[n][k]) % p;
      }
    }
    const StirlingModSmallPrime st(p);
    for (int n = 0; n < kN; n++) {
      for (int k = 0; k < kK; k++) {
        EXPECT_EQ(st.First(n, k), s[n][k]) << "p = " << p << ", n = " << n << ", k = " << k;
        EXPECT_EQ(st.Second(n, k), t[n][k]) << "p = " << p << ", n = " << n << ", k = " << k;
      }
      for (const uint64_t k : {uint64_t(n) + p, uint64_t(1) << 63, ~uint64_t(0)}) {
        EXPECT_EQ(st.First(n, k), 0) << "p = " << p << ", n = " << n << ", k = " << k;
        EXPECT_EQ(st.Second(n, k), 0) << "p = " << p << ", n = " << n << ", k = " << k;
      }
    }
  }
}

TEST(StirlingModSmallPrimeTest, LargeNAndKGreaterThanN) {
  const StirlingModSmallPrime st(5);
  EXPECT_EQ(st.Second(0, 1), 0);
  EXPECT_EQ(st.Second(0, 5), 0);
  const uint64_t n = uint64_t(1) << 62;
  EXPECT_EQ(st.First(n, n + 1), 0);
  EXPECT_EQ(st.Second(n, n + 1), 0);
  EXPECT_EQ(st.First(n, n), 1);
  EXPECT_EQ(st.Second(n, n), 1);
}

}  // namespace
