#include <gtest/gtest.h>

#include <cstdint>
#include <deque>
#include <random>
#include <vector>

#include "snippets/data_structure/foldable_deque.h"

namespace {

// x -> a x + b modulo 2^64, composed first to last: not commutative.
struct Affine {
  uint64_t a, b;
  bool operator==(const Affine&) const = default;
};
Affine op(Affine f, Affine g) { return {f.a * g.a, f.b * g.a + g.b}; }
Affine e() { return {1, 0}; }

TEST(FoldableDequeTest, MatchesBruteForce) {
  std::mt19937_64 rng(1);
  for (int t = 0; t < 100; t++) {
    FoldableDeque<Affine, op, e> deque;
    std::deque<Affine> expected;
    for (int q = 0; q < 200; q++) {
      const int type = expected.empty() ? rng() % 2 : rng() % 4;
      const Affine x = {rng(), rng()};
      if (type == 0) {
        deque.push_front(x);
        expected.push_front(x);
      } else if (type == 1) {
        deque.push_back(x);
        expected.push_back(x);
      } else if (type == 2) {
        ASSERT_EQ(deque.pop_front(), expected.front());
        expected.pop_front();
      } else {
        ASSERT_EQ(deque.pop_back(), expected.back());
        expected.pop_back();
      }
      ASSERT_EQ(deque.size(), (int)expected.size());
      ASSERT_EQ(deque.empty(), expected.empty());
      if (!expected.empty()) {
        ASSERT_EQ(deque.front(), expected.front());
        ASSERT_EQ(deque.back(), expected.back());
      }
      Affine fold = e();
      for (const Affine& y : expected) fold = op(fold, y);
      ASSERT_EQ(deque.AllProd(), fold);
    }
  }
}

}  // namespace
