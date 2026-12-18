#include <gtest/gtest.h>

#include <cstdint>
#include <random>
#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/convolution_arbitrary_mod.h"

namespace {

template <class T>
std::vector<T> Naive(const std::vector<T>& a, const std::vector<T>& b) {
  std::vector<T> c(a.size() + b.size() - 1);
  for (size_t i = 0; i < a.size(); i++) {
    for (size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
  }
  return c;
}

TEST(ConvolutionArbitraryModTest, DefaultTakesEnoughPrimesForMod2To64) {
  std::mt19937_64 rng(1);
  for (int n : {1, 2, 61, 1000}) {
    std::vector<uint64_t> a(n), b(n + 7);
    for (auto& x : a) x = rng();
    for (auto& x : b) x = rng();
    EXPECT_EQ(ConvolutionArbitraryMod(a, b), Naive(a, b));
    EXPECT_EQ(ConvolutionArbitraryMod<5>(a, b), Naive(a, b));
  }
}

TEST(ConvolutionArbitraryModTest, DefaultForMod2To32AndModint) {
  using mint = atcoder::modint1000000007;
  std::mt19937 rng(2);
  for (int n : {1, 61, 1000}) {
    std::vector<uint32_t> a(n), b(n + 3);
    for (auto& x : a) x = rng();
    for (auto& x : b) x = rng();
    EXPECT_EQ(ConvolutionArbitraryMod(a, b), Naive(a, b));
    std::vector<mint> c(n), d(n + 3);
    for (auto& x : c) x = rng();
    for (auto& x : d) x = rng();
    EXPECT_EQ(ConvolutionArbitraryMod(c, d), Naive(c, d));
  }
}

}  // namespace
