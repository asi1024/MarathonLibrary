#include <gtest/gtest.h>

#include <random>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/polynomial_factorization.h"

namespace {

using mint = atcoder::static_modint<7>;
using P = std::vector<mint>;

P Mul(const P& a, const P& b) {
  P c(a.size() + b.size() - 1);
  for (size_t i = 0; i < a.size(); i++) {
    for (size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
  }
  return c;
}

// Whether monic d divides a.
bool Divides(const P& d, P a) {
  for (int i = int(a.size()) - int(d.size()); i >= 0; i--) {
    const mint c = a[i + d.size() - 1];
    for (size_t j = 0; j < d.size(); j++) a[i + j] -= c * d[j];
  }
  for (size_t i = 0; i + 1 < d.size() && i < a.size(); i++) {
    if (a[i] != 0) return false;
  }
  return true;
}

// Whether monic g has no monic factor of degree 1 to deg g / 2.
bool Irreducible(const P& g) {
  const int n = g.size() - 1;
  for (int d = 1; 2 * d <= n; d++) {
    int count = 1;
    for (int i = 0; i < d; i++) count *= 7;
    for (int code = 0; code < count; code++) {
      P h(d + 1);
      for (int i = 0, c = code; i < d; i++, c /= 7) h[i] = c % 7;
      h[d] = 1;
      if (Divides(h, g)) return false;
    }
  }
  return true;
}

TEST(PolynomialFactorizationTest, DropsTheLeadingCoefficient) {
  // 2 x^2 - 2 = 2 (x - 1) (x + 1), with a zero coefficient above it.
  const auto factors = PolynomialFactorization(P{-2, 0, 2, 0});
  ASSERT_EQ(factors.size(), 2u);
  P product{1};
  for (const auto& [g, e] : factors) {
    EXPECT_EQ(e, 1);
    EXPECT_EQ(g.size(), 2u);
    EXPECT_EQ(g.back(), 1);
    product = Mul(product, g);
  }
  EXPECT_EQ(product, (P{-1, 0, 1}));
}

TEST(PolynomialFactorizationTest, MonicIrreducibleFactorsMultiplyToTheMonicF) {
  std::mt19937 rng(1);
  for (int t = 0; t < 300; t++) {
    const int n = 1 + rng() % 7;
    P f(n + 1 + rng() % 3);
    for (int i = 0; i < n; i++) f[i] = rng() % 7;
    f[n] = 1 + rng() % 6;
    const auto factors = PolynomialFactorization(f);
    P product{1};
    for (const auto& [g, e] : factors) {
      EXPECT_GE(g.size(), 2u);
      EXPECT_EQ(g.back(), 1);
      EXPECT_TRUE(Irreducible(g));
      for (int i = 0; i < e; i++) product = Mul(product, g);
    }
    P expected(f.begin(), f.begin() + n + 1);
    for (mint& x : expected) x /= f[n];
    EXPECT_EQ(product, expected);
  }
}

}  // namespace
