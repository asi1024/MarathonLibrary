#include <gtest/gtest.h>

#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/fps_sparse.h"

namespace {

using mint = atcoder::modint998244353;
using Sparse = std::vector<std::pair<int, mint>>;

TEST(FpsSparseTest, NoTermsForNZero) {
  const Sparse one_plus{{0, 1}, {2, 3}}, shifted{{1, 2}, {3, 5}}, exp_arg{{1, 2}, {4, 7}};
  for (uint64_t k : {0, 1, 3}) {
    EXPECT_TRUE(SparseFpsPow(one_plus, k, 0).empty());
    EXPECT_TRUE(SparseFpsPow(shifted, k, 0).empty());
    EXPECT_TRUE(SparseFpsPow(Sparse{}, k, 0).empty());
  }
  EXPECT_TRUE(SparseFpsInv(one_plus, 0).empty());
  EXPECT_TRUE(SparseFpsExp(exp_arg, 0).empty());
  EXPECT_TRUE(SparseFpsLog(one_plus, 0).empty());
  EXPECT_TRUE(SparseFpsSqrt(one_plus, 0).empty());
}

TEST(FpsSparseTest, PowOfTheFirstTerms) {
  // (2 x + 5 x^3)^2 = 4 x^2 + 20 x^4 + 25 x^6, and f^0 = 1.
  const Sparse f{{1, 2}, {3, 5}};
  EXPECT_EQ(SparseFpsPow(f, 2, 6), (std::vector<mint>{0, 0, 4, 0, 20, 0}));
  EXPECT_EQ(SparseFpsPow(f, 0, 1), (std::vector<mint>{1}));
  EXPECT_EQ(SparseFpsPow(f, 1, 1), (std::vector<mint>{0}));
}

}  // namespace
