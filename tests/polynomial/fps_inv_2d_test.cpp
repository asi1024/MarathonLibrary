#include <gtest/gtest.h>

#include <random>
#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/multivariate_convolution.h"
#include "snippets/polynomial/fps_inv_2d.h"

namespace {

using mint = atcoder::modint998244353;

TEST(FpsInv2DTest, ShortFIsPaddedWithZeros) {
  std::mt19937 rng(1);
  for (int t = 0; t < 100; t++) {
    const int n = 1 + rng() % 6, m = 1 + rng() % 6;
    std::vector<mint> f(1 + rng() % (n * m));  // possibly shorter than n m
    for (auto& x : f) x = rng();
    if (f[0] == 0) f[0] = 1;
    const std::vector<mint> g = FpsInv2D(f, n, m);
    ASSERT_EQ(int(g.size()), n * m);
    std::vector<mint> h(n * m), one(n * m);
    one[0] = 1;
    for (int k = 0; k < int(f.size()); k++) {
      for (int l = 0; l < n * m; l++) {
        const int i = k / m + l / m, j = k % m + l % m;
        if (i < n && j < m) h[i * m + j] += f[k] * g[l];
      }
    }
    EXPECT_EQ(h, one);
    // The same layout as MultivariateConvolution with the sizes {m, n}.
    f.resize(n * m);
    EXPECT_EQ(MultivariateConvolution({m, n}, f, g), one);
  }
}

}  // namespace
