#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "snippets/number_theory/sqrt_mod.h"

namespace {

// x is a square root of y mod p, or -1 and y has none.
void Check(uint64_t y, uint64_t p, int64_t x) {
  bool exists = false;
  for (uint64_t z = 0; z < p; z++) exists |= z * z % p == y % p;
  if (x == -1) {
    EXPECT_FALSE(exists) << y << ' ' << p;
  } else {
    ASSERT_GE(x, 0);
    EXPECT_LT(uint64_t(x), p) << y << ' ' << p;
    EXPECT_EQ(uint64_t(x) * uint64_t(x) % p, y % p) << y << ' ' << p;
  }
}

TEST(SqrtModTest, MatchesBruteForce) {
  for (uint64_t p : {2, 3, 5, 7, 11, 13, 17, 41, 97, 193}) {
    for (uint64_t y = 0; y < 3 * p; y++) Check(y, p, SqrtMod(y, p));
  }
}

TEST(SqrtModTest, LargeY) {
  for (uint64_t p : {2, 3, 5, 13, 97}) {
    for (uint64_t y : {UINT64_MAX, UINT64_MAX - 1, uint64_t(1) << 63, 1000000000000000000ull}) {
      Check(y, p, SqrtMod(y, p));
    }
  }
  const uint64_t p = 998244353;
  for (uint64_t y : {p, p + 1, p + 4, 5 * p + 9, UINT64_MAX}) {
    const int64_t x = SqrtMod(y, p);
    ASSERT_NE(x, -1) << y;
    EXPECT_EQ(uint64_t(x) * uint64_t(x) % p, y % p) << y;
  }
  EXPECT_EQ(SqrtMod(p + 3, p), -1);  // 3 is a non-residue
}

}  // namespace
