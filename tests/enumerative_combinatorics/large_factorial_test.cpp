#include <gtest/gtest.h>

#include <cstdint>

#include <atcoder/modint>

#include "snippets/enumerative_combinatorics/large_factorial.h"

namespace {

// 40961 = 5 * 2^13 + 1: with v = 2^7, the table has 320 blocks, more than the v + 1 points.
using mint = atcoder::static_modint<40961>;

TEST(LargeFactorialTest, MatchesTheProductForEveryNBelowP) {
  const LargeFactorial<mint> f(7);
  mint expected = 1;
  for (uint32_t n = 0; n < uint32_t(mint::mod()); n++) {
    if (n > 0) expected *= n;
    ASSERT_EQ(f.Factorial(n).val(), expected.val()) << "n = " << n;
  }
}

TEST(LargeFactorialTest, ZeroFromPOn) {
  const LargeFactorial<mint> f(7);
  const uint64_t p = mint::mod();
  for (const uint64_t n : {p, p + 1, 2 * p - 1, (uint64_t(1) << 32) + 5, ~uint64_t(0)}) {
    EXPECT_EQ(f.Factorial(n).val(), 0u) << "n = " << n;
  }
}

}  // namespace
