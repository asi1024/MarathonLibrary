#include <gtest/gtest.h>

// unionfind.h relies on the prelude of main.cpp for the standard headers.
#include <algorithm>
#include <cstdint>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "snippets/unionfind.h"

namespace {

TEST(RollbackUnionFindTest, StartsFullySeparated) {
  RollbackUnionFind uf(5);
  EXPECT_EQ(uf.components, 5);
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(uf.Find(i), i) << "element " << i;
    EXPECT_EQ(uf.Size(i), 1) << "element " << i;
    for (int j = i + 1; j < 5; j++) EXPECT_FALSE(uf.Same(i, j)) << i << " vs " << j;
  }
}

TEST(RollbackUnionFindTest, UniteJoinsTwoComponents) {
  RollbackUnionFind uf(5);
  EXPECT_TRUE(uf.Unite(1, 3));
  EXPECT_TRUE(uf.Same(1, 3));
  EXPECT_EQ(uf.Size(1), 2);
  EXPECT_EQ(uf.Size(3), 2);
  EXPECT_EQ(uf.components, 4);
  EXPECT_FALSE(uf.Same(1, 2));
}

TEST(RollbackUnionFindTest, UniteIsIdempotent) {
  RollbackUnionFind uf(5);
  ASSERT_TRUE(uf.Unite(1, 3));
  const int time = uf.Time();

  EXPECT_FALSE(uf.Unite(1, 3)) << "already connected";
  EXPECT_FALSE(uf.Unite(3, 1)) << "already connected, other order";
  EXPECT_EQ(uf.Time(), time) << "a no-op Unite must not be recorded";
  EXPECT_EQ(uf.components, 4);
}

TEST(RollbackUnionFindTest, UniteIsTransitive) {
  RollbackUnionFind uf(6);
  uf.Unite(0, 1);
  uf.Unite(2, 3);
  uf.Unite(1, 2);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) EXPECT_TRUE(uf.Same(i, j)) << i << " vs " << j;
    EXPECT_EQ(uf.Size(i), 4) << "element " << i;
    EXPECT_FALSE(uf.Same(i, 4));
  }
  EXPECT_EQ(uf.components, 3);
}

TEST(RollbackUnionFindTest, FindDoesNotModifyTheStructure) {
  // Path compression would write slots the undo log knows nothing about.
  RollbackUnionFind uf(8);
  uf.Unite(0, 1);
  uf.Unite(2, 3);
  uf.Unite(0, 2);
  uf.Unite(4, 5);
  uf.Unite(0, 4);

  const std::vector<int> before = uf.data;
  const int time = uf.Time();
  for (int i = 0; i < 8; i++) uf.Find(i);
  for (int i = 0; i < 8; i++) uf.Size(i);
  for (int i = 0; i < 8; i++) uf.Same(i, (i + 1) % 8);

  EXPECT_EQ(uf.data, before) << "Find must not compress paths";
  EXPECT_EQ(uf.Time(), time) << "queries must not touch the undo log";
}

TEST(RollbackUnionFindTest, AttachesTheSmallerTreeToTheLarger) {
  RollbackUnionFind uf(8);
  uf.Unite(0, 1);
  uf.Unite(0, 2);
  uf.Unite(0, 3);  // {0,1,2,3}
  uf.Unite(4, 5);  // {4,5}
  const int big = uf.Find(0);

  ASSERT_TRUE(uf.Unite(4, 0));
  EXPECT_EQ(uf.Find(4), big) << "the larger tree's root must survive the merge";
  EXPECT_EQ(uf.Size(5), 6);
}

TEST(RollbackUnionFindTest, UndoReversesTheLastMerge) {
  RollbackUnionFind uf(4);
  uf.Unite(0, 1);
  const std::vector<int> after_first = uf.data;

  uf.Unite(2, 3);
  ASSERT_TRUE(uf.Same(2, 3));

  EXPECT_TRUE(uf.Undo());
  EXPECT_FALSE(uf.Same(2, 3));
  EXPECT_TRUE(uf.Same(0, 1)) << "the earlier merge must survive";
  EXPECT_EQ(uf.data, after_first);
  EXPECT_EQ(uf.components, 3);
}

TEST(RollbackUnionFindTest, UndoSkipsCallsThatChangedNothing) {
  RollbackUnionFind uf(4);
  uf.Unite(0, 1);
  uf.Unite(2, 3);
  ASSERT_FALSE(uf.Unite(0, 1));  // not recorded

  EXPECT_TRUE(uf.Undo());
  EXPECT_FALSE(uf.Same(2, 3)) << "Undo walks back over merges, not over calls";
  EXPECT_TRUE(uf.Same(0, 1));
}

TEST(RollbackUnionFindTest, UndoReportsAnEmptyLog) {
  RollbackUnionFind uf(4);
  EXPECT_FALSE(uf.Undo());

  uf.Unite(0, 1);
  EXPECT_TRUE(uf.Undo());
  EXPECT_FALSE(uf.Undo());
  EXPECT_EQ(uf.components, 4);
}

TEST(RollbackUnionFindTest, RollbackReturnsToTheTakenToken) {
  RollbackUnionFind uf(6);
  uf.Unite(0, 1);
  const int time = uf.Time();
  const std::vector<int> snapshot = uf.data;

  uf.Unite(2, 3);
  uf.Unite(4, 5);
  uf.Unite(0, 2);
  ASSERT_EQ(uf.components, 2);

  uf.Rollback(time);
  EXPECT_EQ(uf.data, snapshot);
  EXPECT_EQ(uf.components, 5);
  EXPECT_TRUE(uf.Same(0, 1));
  EXPECT_FALSE(uf.Same(2, 3));
}

TEST(RollbackUnionFindTest, RollbackToTheCurrentTimeDoesNothing) {
  RollbackUnionFind uf(4);
  uf.Unite(0, 1);
  const std::vector<int> before = uf.data;
  uf.Rollback(uf.Time());
  EXPECT_EQ(uf.data, before);
  EXPECT_EQ(uf.components, 3);
}

TEST(RollbackUnionFindTest, RollbackToZeroClearsEverything) {
  RollbackUnionFind uf(5);
  uf.Unite(0, 1);
  uf.Unite(1, 2);
  uf.Unite(3, 4);

  uf.Rollback(0);
  EXPECT_EQ(uf.components, 5);
  EXPECT_TRUE(uf.history.empty());
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(uf.Size(i), 1) << "element " << i;
    for (int j = i + 1; j < 5; j++) EXPECT_FALSE(uf.Same(i, j)) << i << " vs " << j;
  }
}

TEST(RollbackUnionFindTest, NestedTokensUnwindInOrder) {
  // The shape a backtracking search relies on: take a token per level, then
  // unwind them innermost first.
  RollbackUnionFind uf(8);
  const int outer = uf.Time();
  uf.Unite(0, 1);
  const int inner = uf.Time();
  uf.Unite(2, 3);
  uf.Unite(4, 5);

  uf.Rollback(inner);
  EXPECT_TRUE(uf.Same(0, 1));
  EXPECT_FALSE(uf.Same(2, 3));
  EXPECT_FALSE(uf.Same(4, 5));

  uf.Rollback(outer);
  EXPECT_FALSE(uf.Same(0, 1));
  EXPECT_EQ(uf.components, 8);
}

TEST(RollbackUnionFindTest, HandlesASingleElement) {
  RollbackUnionFind uf(1);
  EXPECT_EQ(uf.components, 1);
  EXPECT_EQ(uf.Size(0), 1);
  EXPECT_TRUE(uf.Same(0, 0));
  EXPECT_FALSE(uf.Unite(0, 0));
  EXPECT_FALSE(uf.Undo());
}

// Keeps a plain label per element and relabels a whole group on every merge:
// slow, but there is nothing in it to get wrong.
class ReferenceUnionFind {
public:
  explicit ReferenceUnionFind(int n) : label_(n) {
    for (int i = 0; i < n; i++) label_[i] = i;
  }

  bool Same(int x, int y) const { return label_[x] == label_[y]; }
  int Size(int x) const { return std::count(label_.begin(), label_.end(), label_[x]); }
  int Components() const {
    const std::set<int> roots(label_.begin(), label_.end());
    return static_cast<int>(roots.size());
  }

  bool Unite(int x, int y) {
    if (label_[x] == label_[y]) return false;
    const int from = label_[y];
    const int to = label_[x];
    for (int& l : label_) {
      if (l == from) l = to;
    }
    return true;
  }

  std::vector<int> Snapshot() const { return label_; }
  void Restore(const std::vector<int>& snapshot) { label_ = snapshot; }

private:
  std::vector<int> label_;
};

TEST(RollbackUnionFindTest, MatchesReferenceUnderRandomOperations) {
  constexpr int kElements = 12;
  constexpr int kSteps = 5000;

  for (uint32_t seed = 1; seed <= 8; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    std::mt19937 rng(seed);
    RollbackUnionFind actual(kElements);
    ReferenceUnionFind expected(kElements);

    // Parallel stacks of tokens: the real one, and the reference's full state.
    std::vector<int> tokens;
    std::vector<std::vector<int>> snapshots;
    int rollbacks = 0;

    auto find_mismatch = [&]() -> int {
      for (int i = 0; i < kElements; i++) {
        if (actual.Size(i) != expected.Size(i)) return i;
        for (int j = 0; j < kElements; j++) {
          if (actual.Same(i, j) != expected.Same(i, j)) return i;
        }
      }
      return -1;
    };

    for (int step = 0; step < kSteps; step++) {
      const int roll = std::uniform_int_distribution<int>(0, 99)(rng);
      const int x = std::uniform_int_distribution<int>(0, kElements - 1)(rng);
      const int y = std::uniform_int_distribution<int>(0, kElements - 1)(rng);

      if (roll < 55) {
        ASSERT_EQ(actual.Unite(x, y), expected.Unite(x, y)) << "step " << step;
      } else if (roll < 80) {
        tokens.push_back(actual.Time());
        snapshots.push_back(expected.Snapshot());
      } else if (!tokens.empty()) {
        // Unwind to a random depth, so both single and multi-level rollbacks
        // are exercised. Rollback() drives Undo() internally.
        std::uniform_int_distribution<size_t> pick(0, tokens.size() - 1);
        const size_t depth = pick(rng);
        actual.Rollback(tokens[depth]);
        expected.Restore(snapshots[depth]);
        tokens.resize(depth);
        snapshots.resize(depth);
        rollbacks++;
      } else {
        // No token to unwind to yet; merge instead of wasting the step.
        ASSERT_EQ(actual.Unite(x, y), expected.Unite(x, y)) << "step " << step;
      }

      ASSERT_EQ(actual.components, expected.Components()) << "step " << step;
      const int mismatch = find_mismatch();
      ASSERT_EQ(mismatch, -1) << "seed " << seed << ", step " << step << ", element " << mismatch;
    }

    EXPECT_GT(rollbacks, 0) << "the sequence never rolled back; seed " << seed;
  }
}

}  // namespace
