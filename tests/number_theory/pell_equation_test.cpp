#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

#include "snippets/number_theory/pell_equation.h"

namespace {

using Pair = std::pair<uint64_t, uint64_t>;
using Solutions = std::vector<Pair>;

// The first k solutions, or all of them if there are fewer.
Solutions First(uint64_t d, int64_t n = 1, int k = 1000) {
  PellEquation pell(d, n);
  Solutions result;
  while ((int)result.size() < k) {
    const auto s = pell.Next();
    if (!s) break;
    result.push_back(*s);
  }
  return result;
}

bool IsSquare(uint64_t v) {
  const uint64_t r = std::sqrt(double(v));
  for (uint64_t s = r > 0 ? r - 1 : 0; s <= r + 1; s++) {
    if ((unsigned __int128)s * s == v) return true;
  }
  return false;
}

// x^2 - d y^2 = n, without overflow.
bool Solves(uint64_t d, int64_t n, Pair s) {
  unsigned __int128 dy2;
  if (__builtin_mul_overflow((unsigned __int128)s.second * s.second, d, &dy2)) return false;
  return __int128((unsigned __int128)s.first * s.first - dy2) == n;
}

// The powers (x, y) (x1, y1)^i, i >= 0, while they fit in 64 bits.
Solutions Powers(uint64_t d, Pair s, Pair e) {
  Solutions result;
  for (unsigned __int128 x = s.first, y = s.second; x >> 64 == 0 && y >> 64 == 0;) {
    result.push_back({uint64_t(x), uint64_t(y)});
    unsigned __int128 dy, dye;
    if (__builtin_mul_overflow(y * e.second, d, &dye) || x * e.first >> 64 != 0) break;
    dy = x * e.second + y * e.first;
    x = x * e.first + dye, y = dy;
  }
  return result;
}

TEST(PellEquationTest, LeastSolutions) {
  EXPECT_EQ(First(2, 1, 1), (Solutions{{3, 2}}));
  EXPECT_EQ(First(3, 1, 1), (Solutions{{2, 1}}));
  EXPECT_EQ(First(7, 1, 1), (Solutions{{8, 3}}));
  EXPECT_EQ(First(13, 1, 1), (Solutions{{649, 180}}));
  EXPECT_EQ(First(61, 1, 1), (Solutions{{1766319049, 226153980}}));
  EXPECT_EQ(First(109, 1, 1), (Solutions{{158070671986249, 15140424455100}}));
}

TEST(PellEquationTest, NextGivesThePowers) {
  EXPECT_EQ(First(2, 1, 4), (Solutions{{3, 2}, {17, 12}, {99, 70}, {577, 408}}));
  for (uint64_t d = 2; d <= 300; d++) {
    const Solutions all = First(d, 1);
    if (all.empty()) continue;
    EXPECT_EQ(all, Powers(d, all[0], all[0])) << d;
  }
}

TEST(PellEquationTest, SquaresHaveNone) {
  for (uint64_t d : {0ull, 1ull, 4ull, 1000000ull, 4294967295ull * 4294967295ull}) {
    for (int64_t n : {1, -1, 7, -9, 16}) {
      EXPECT_EQ(PellEquation(d, n).Next(), std::nullopt) << d << ' ' << n;
    }
  }
}

TEST(PellEquationTest, TooLargeForSixtyFourBits) {
  EXPECT_EQ(First(661), Solutions{});  // x1 has 38 digits
  EXPECT_EQ(First(991), Solutions{});  // x1 has 30 digits
  EXPECT_EQ(First(661, 3), Solutions{});
}

TEST(PellEquationTest, StopsAtTheTopOfTheRange) {
  // d = n^2 - 1 gives (n, 1), and d = n^2 + 1 gives (2 n^2 + 1, 2 n); the next ones are too large.
  EXPECT_EQ(First(UINT64_MAX), (Solutions{{uint64_t(1) << 32, 1}}));
  const uint64_t n = uint64_t(1) << 31;
  EXPECT_EQ(First(n * n + 1), (Solutions{{2 * n * n + 1, 2 * n}}));
}

TEST(PellEquationTest, StaysEnded) {
  PellEquation pell(UINT64_MAX);
  EXPECT_TRUE(pell.Next());
  for (int i = 0; i < 3; i++) EXPECT_EQ(pell.Next(), std::nullopt);
}

TEST(PellEquationTest, LeastMatchesBruteForce) {
  constexpr uint64_t Y_MAX = 100000;
  for (const int64_t n : {1, -1}) {
    for (uint64_t d = 2; d <= 100; d++) {
      if (IsSquare(d)) continue;
      uint64_t y = 1;
      while (y <= Y_MAX && !(int64_t(d * y * y) + n >= 0 && IsSquare(d * y * y + n))) y++;
      const Solutions r = First(d, n, 1);
      if (y <= Y_MAX) {
        ASSERT_EQ(r.size(), 1u) << d << ' ' << n;
        EXPECT_EQ(r[0], Pair(std::llround(std::sqrt(double(d * y * y + n))), y)) << d << ' ' << n;
      } else if (!r.empty()) {
        EXPECT_GT(r[0].second, Y_MAX) << d << ' ' << n;
        EXPECT_TRUE(Solves(d, n, r[0])) << d << ' ' << n;
      }
    }
  }
}

TEST(PellEquationTest, NegativeOne) {
  EXPECT_EQ(First(2, -1, 3), (Solutions{{1, 1}, {7, 5}, {41, 29}}));
  EXPECT_EQ(First(5, -1, 1), (Solutions{{2, 1}}));
  EXPECT_EQ(First(13, -1, 1), (Solutions{{18, 5}}));
  EXPECT_EQ(First(29, -1, 1), (Solutions{{70, 13}}));
  EXPECT_EQ(First(61, -1, 1), (Solutions{{29718, 3805}}));
  EXPECT_EQ(First(3, -1), Solutions{});  // the period of sqrt(3) is even
  EXPECT_EQ(First(7, -1), Solutions{});
  EXPECT_EQ(First(25, -1), Solutions{});
  // The odd powers of the least, by the least for +1, which may be too large itself.
  for (uint64_t d = 2; d <= 300; d++) {
    const Solutions all = First(d, -1), one = First(d, 1, 1);
    if (all.empty()) continue;
    EXPECT_EQ(all, one.empty() ? Solutions{all[0]} : Powers(d, all[0], one[0])) << d;
  }
}

TEST(PellEquationTest, NegativeFitsWhereThePositiveDoesNot) {
  // d = k^2 + 1 gives (k, 1) for -1, and 2 k^2 + 1 > 2^64 for +1.
  const uint64_t k = 4294967295;
  EXPECT_EQ(First(k * k + 1, -1), (Solutions{{k, 1}}));
  EXPECT_EQ(First(k * k + 1), Solutions{});
}

TEST(PellEquationTest, GeneralKnownSolutions) {
  EXPECT_EQ(First(2, 7, 4), (Solutions{{3, 1}, {5, 3}, {13, 9}, {27, 19}}));
  EXPECT_EQ(First(2, -79, 4), (Solutions{{7, 8}, {11, 10}, {53, 38}, {73, 52}}));
  EXPECT_EQ(First(3, 2), Solutions{});  // x^2 = 2 mod 3 has no root
  EXPECT_EQ(First(7, 9, 3), (Solutions{{4, 1}, {11, 4}, {24, 9}}));  // not (3, 0): y > 0
  const uint64_t k = 3000000000;  // d = k^2 + 1: (k, 1) solves -1
  EXPECT_EQ(First(k * k + 1, -4), (Solutions{{2 * k, 2}}));
  EXPECT_EQ(First(5, 0), Solutions{});
}

TEST(PellEquationTest, GeneralMatchesBruteForce) {
  constexpr int64_t Y_MAX = 400;
  size_t total = 0;
  for (int64_t d = 2; d <= 40; d++) {
    if (IsSquare(d)) continue;
    for (int64_t n = -40; n <= 40; n++) {
      Solutions expected;
      for (int64_t y = 1; y <= Y_MAX; y++) {
        const int64_t v = n + d * y * y;
        if (v > 0 && IsSquare(v)) expected.push_back({std::llround(std::sqrt(double(v))), y});
      }
      Solutions result;
      PellEquation pell(d, n);
      for (auto s = pell.Next(); s && int64_t(s->second) <= Y_MAX; s = pell.Next()) {
        result.push_back(*s);
      }
      EXPECT_EQ(result, expected) << d << ' ' << n;
      total += expected.size();
    }
  }
  EXPECT_GT(total, 1000u);
}

TEST(PellEquationTest, EveryClassGoesOnToTheTop) {
  // s (x1 + y1 sqrt(d)) is a later solution while it fits in 64 bits, as the classes end in turn.
  int checked = 0;
  for (uint64_t d = 2; d <= 60; d++) {
    if (IsSquare(d)) continue;
    const Pair one = First(d, 1, 1)[0];
    for (int64_t n = -60; n <= 60; n++) {
      const Solutions all = First(d, n);
      for (const Pair& s : all) {
        const Solutions powers = Powers(d, s, one);
        if (powers.size() < 2) continue;
        EXPECT_TRUE(std::ranges::binary_search(all, powers[1])) << d << ' ' << n;
        checked++;
      }
    }
  }
  EXPECT_GT(checked, 10000);
}

TEST(PellEquationTest, RandomLargeDSolveInOrder) {
  std::mt19937_64 rng(1);
  int found = 0;
  for (int i = 0; i < 20000 && found < 2000; i++) {
    const uint64_t d = rng() >> (rng() % 60);
    const int64_t n = i % 4 == 0 ? 1 : i % 4 == 1 ? -1 : int64_t(rng() % 2001) - 1000;
    PellEquation pell(d, n);
    Pair last = {0, 0};
    for (auto s = pell.Next(); s; s = pell.Next()) {
      EXPECT_TRUE(Solves(d, n, *s)) << d << ' ' << n;
      EXPECT_TRUE(s->first > last.first && s->second > last.second) << d << ' ' << n;
      last = *s;
      found++;
    }
  }
  EXPECT_GT(found, 100);
}

}  // namespace
