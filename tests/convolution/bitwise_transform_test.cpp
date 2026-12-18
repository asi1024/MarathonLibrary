#include <gtest/gtest.h>

#include <random>
#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/bitwise_transform.h"

namespace {

template <class T>
std::vector<T> NaiveXor(const std::vector<T>& a, const std::vector<T>& b) {
  std::vector<T> c(a.size());
  for (size_t i = 0; i < a.size(); i++) {
    for (size_t j = 0; j < b.size(); j++) c[i ^ j] += a[i] * b[j];
  }
  return c;
}

TEST(BitwiseTransformTest, XorConvolutionOfIntegersIsExact) {
  std::mt19937 rng(1);
  for (int n = 0; n <= 6; n++) {
    std::vector<long long> a(1 << n), b(1 << n);
    for (auto& x : a) x = int(rng() % 2001) - 1000;
    for (auto& x : b) x = rng() % 1000;
    EXPECT_EQ(XorConvolution(a, b), NaiveXor(a, b));
  }
}

TEST(BitwiseTransformTest, XorConvolutionOfModints) {
  using mint = atcoder::modint998244353;
  std::mt19937 rng(2);
  for (int n = 0; n <= 6; n++) {
    std::vector<mint> a(1 << n), b(1 << n);
    for (auto& x : a) x = rng();
    for (auto& x : b) x = rng();
    EXPECT_EQ(XorConvolution(a, b), NaiveXor(a, b));
  }
}

}  // namespace
