#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include <atcoder/math>

#include "snippets/number_theory/kth_root_mod.h"

namespace {

// x^k mod p, with 0^0 = 1.
uint64_t Pow(uint64_t x, uint64_t k, uint64_t p) { return atcoder::pow_mod(x, k, p); }

// Whether each residue mod p is a k-th power.
std::vector<bool> Powers(uint64_t k, uint64_t p) {
  std::vector<bool> power(p);
  for (uint64_t z = 0; z < p; z++) power[Pow(z, k, p)] = true;
  return power;
}

// KthRootMod(k, y, p) is a k-th root of y, or -1 and y has none.
void Check(uint64_t k, uint64_t y, uint64_t p, const std::vector<bool>& power) {
  const int64_t x = KthRootMod(k, y, p);
  if (x == -1) {
    EXPECT_FALSE(power[y % p]) << k << ' ' << y << ' ' << p;
  } else {
    ASSERT_GE(x, 0);
    EXPECT_LT(uint64_t(x), p) << k << ' ' << y << ' ' << p;
    EXPECT_EQ(Pow(x, k, p), y % p) << k << ' ' << y << ' ' << p;
  }
}

TEST(KthRootModTest, MatchesBruteForce) {
  // p - 1 with high powers of small primes, for the Adleman-Manders-Miller steps.
  for (uint64_t p : {2, 3, 5, 7, 13, 17, 19, 37, 73, 97}) {
    for (uint64_t k = 0; k <= p + 1; k++) {
      const std::vector<bool> power = Powers(k, p);
      for (uint64_t y = 0; y < 2 * p + 2; y++) Check(k, y, p, power);
    }
  }
}

TEST(KthRootModTest, LargeY) {
  for (uint64_t p : {2, 3, 7, 17, 73}) {
    for (uint64_t k : {0, 1, 2, 3, 4, 8, 9}) {
      const std::vector<bool> power = Powers(k, p);
      for (uint64_t y : {UINT64_MAX, uint64_t(1) << 63, 1000000000000000000ull, 5 * p}) {
        Check(k, y, p, power);
      }
    }
  }
  const uint64_t p = 998244353;  // p - 1 = 2^23 7 17
  for (uint64_t k : {1, 2, 7, 1 << 20}) {
    for (uint64_t m : {uint64_t(1), uint64_t(3), uint64_t(1000000000), UINT64_MAX / p - 1}) {
      const uint64_t y = Pow(3, k, p) + m * p;  // a k-th power, plus a multiple of p
      const int64_t x = KthRootMod(k, y, p);
      ASSERT_NE(x, -1) << k << ' ' << y;
      EXPECT_EQ(Pow(x, k, p), y % p) << k << ' ' << y;
    }
  }
  EXPECT_EQ(KthRootMod(0, p + 1, p), 1);
  EXPECT_EQ(KthRootMod(0, p, p), -1);
  EXPECT_EQ(KthRootMod(5, p, p), 0);
}

}  // namespace
