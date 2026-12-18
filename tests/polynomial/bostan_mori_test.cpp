#include <gtest/gtest.h>

#include <random>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/berlekamp_massey.h"
#include "snippets/polynomial/bostan_mori.h"

namespace {

using mint = atcoder::modint998244353;

TEST(BostanMoriTest, LinearRecurrenceMatchesTheTermsOneByOne) {
  std::mt19937 rng(1);
  for (int t = 0; t < 30; t++) {
    const int d = rng() % 9, terms = 2 * d + 60;
    std::vector<mint> a(terms), q(d + 1);
    q[0] = 1;
    for (int j = 1; j <= d; j++) q[j] = rng() % 3 == 0 ? 0 : rng();
    for (int i = 0; i < terms; i++) {
      if (i < d) a[i] = rng() % 3 == 0 ? 0 : rng();
      for (int j = 1; i >= d && j <= d; j++) a[i] -= q[j] * a[i - j];
    }

    const std::vector<mint> first(a.begin(), a.begin() + d + rng() % (d + 1));  // d or more
    const std::vector<mint> known(a.begin(), a.begin() + 2 * d);
    const std::vector<mint> found = BerlekampMassey(known);
    for (int k = 0; k < terms; k++) {
      EXPECT_EQ(LinearRecurrence(first, q, k), a[k]);
      EXPECT_EQ(LinearRecurrence(known, found, k), a[k]);
      const int m = 1 + rng() % (terms - k);
      const std::vector<mint> expected(a.begin() + k, a.begin() + k + m);
      EXPECT_EQ(LinearRecurrenceRange(first, q, k, m), expected);
      EXPECT_EQ(LinearRecurrenceRange(known, found, k, m), expected);
    }
  }
}

}  // namespace
