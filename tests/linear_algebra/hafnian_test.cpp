#include <gtest/gtest.h>

#include <cstdint>
#include <random>
#include <vector>

#include "snippets/linear_algebra/hafnian.h"

namespace {

// The sum over the perfect matchings of the vertices not in used, mod m.
uint64_t BruteForce(const std::vector<std::vector<uint64_t>>& a, uint64_t m, uint32_t used = 0) {
  const int n = a.size();
  int i = 0;
  while (i < n && (used >> i & 1)) i++;
  if (i == n) return 1 % m;
  uint64_t sum = 0;
  for (int j = i + 1; j < n; j++) {
    if (used >> j & 1) continue;
    sum = (sum + a[i][j] % m * BruteForce(a, m, used | 1u << i | 1u << j)) % m;
  }
  return sum;
}

template <uint32_t MOD>
void CheckRandom() {
  std::mt19937_64 rng(1);
  for (int n = 0; n <= 12; n += 2) {
    for (int iter = 0; iter < 20; iter++) {
      std::vector a(n, std::vector<uint64_t>(n));
      for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) a[i][j] = a[j][i] = iter % 2 ? rng() : rng() % 3;
      }
      ASSERT_EQ(Hafnian<MOD>(a), BruteForce(a, MOD)) << n << ' ' << iter;
    }
  }
}

TEST(HafnianTest, MatchesBruteForce) { CheckRandom<998244353>(); }

TEST(HafnianTest, CompositeModulus) {
  CheckRandom<1000000001>();  // 7 11 13 19 52579
  CheckRandom<15>();
}

}  // namespace
