#include <gtest/gtest.h>

#include <algorithm>
#include <climits>
#include <random>

#include "snippets/number_theory/min_of_mod_of_linear.h"

namespace {

long long BruteForce(long long n, long long m, long long a, long long b) {
  long long result = m;
  for (long long x = 0; x < n; x++) {
    const long long v = ((__int128)a * x + b) % m;
    result = std::min(result, v < 0 ? v + m : v);
  }
  return result;
}

TEST(MinOfModOfLinearTest, MatchesBruteForce) {
  for (long long m = 1; m <= 10; m++) {
    for (long long n = 1; n <= 2 * m + 1; n++) {
      for (long long a = -2 * m; a <= 2 * m; a++) {
        for (long long b = -2 * m; b <= 2 * m; b++) {
          ASSERT_EQ(MinOfModOfLinear(n, m, a, b), BruteForce(n, m, a, b))
              << n << ' ' << m << ' ' << a << ' ' << b;
        }
      }
    }
  }
}

TEST(MinOfModOfLinearTest, LargeAAndB) {
  std::mt19937_64 rng(1);
  for (int i = 0; i < 10000; i++) {
    const long long n = rng() % 100 + 1, m = rng() % 1000 + 1;
    const long long a = rng(), b = rng();  // any sign, up to 2^63 in absolute value
    ASSERT_EQ(MinOfModOfLinear(n, m, a, b), BruteForce(n, m, a, b))
        << n << ' ' << m << ' ' << a << ' ' << b;
  }
  const long long m = 1000000007;
  for (long long a : {LLONG_MIN, LLONG_MAX, -m, -1ll}) {
    for (long long b : {LLONG_MIN, LLONG_MAX, -m - 1, -1ll}) {
      ASSERT_EQ(MinOfModOfLinear(1000, m, a, b), BruteForce(1000, m, a, b)) << a << ' ' << b;
    }
  }
}

}  // namespace
