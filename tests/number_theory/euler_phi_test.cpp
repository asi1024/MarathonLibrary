#include <gtest/gtest.h>

#include <cstdint>
#include <numeric>

#include "snippets/number_theory/divisors.h"
#include "snippets/number_theory/euler_phi.h"

namespace {

TEST(EulerPhiTest, MatchesBruteForce) {
  for (uint64_t n = 1; n <= 1000; n++) {
    uint64_t expected = 0;
    for (uint64_t x = 1; x <= n; x++) expected += std::gcd(x, n) == 1;
    ASSERT_EQ(EulerPhi(n), expected) << n;
  }
}

TEST(EulerPhiTest, LargeValues) {
  EXPECT_EQ(EulerPhi(998244353), 998244352u);
  EXPECT_EQ(EulerPhi(1000000000000000000), 400000000000000000u);
  const uint64_t p = 4294967291;  // the greatest prime below 2^32
  EXPECT_EQ(EulerPhi(p * p), p * (p - 1));
  EXPECT_EQ(EulerPhi(uint64_t(1) << 63), uint64_t(1) << 62);
  // 2^64 - 1 = 3 5 17 257 641 65537 6700417
  EXPECT_EQ(EulerPhi(UINT64_MAX), 2ull * 4 * 16 * 256 * 640 * 65536 * 6700416);
}

TEST(EulerPhiTest, SumsToNOverTheDivisors) {
  for (uint64_t n : {735134400ull, 999999999999999999ull, 1234567890123456789ull}) {
    uint64_t sum = 0;
    for (uint64_t d : Divisors(n)) sum += EulerPhi(d);
    EXPECT_EQ(sum, n);
  }
}

}  // namespace
