#include <gtest/gtest.h>

#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "snippets/data_structure/reset_array.h"

namespace {

TEST(ResetArrayTest, IsEmptyAfterConstruction) {
  ResetArray<int> a(4);
  for (int i = 0; i < 4; i++) {
    EXPECT_FALSE(a.Has(i)) << "index " << i;
    EXPECT_EQ(a.Get(i), 0) << "index " << i;
  }
}

TEST(ResetArrayTest, SetMakesValueVisible) {
  ResetArray<int> a(4);
  a.Set(2, 42);
  EXPECT_TRUE(a.Has(2));
  EXPECT_EQ(a.Get(2), 42);
}

TEST(ResetArrayTest, SetDoesNotAffectOtherIndices) {
  ResetArray<int> a(4);
  a.Set(2, 42);
  for (int i : {0, 1, 3}) {
    EXPECT_FALSE(a.Has(i)) << "index " << i;
    EXPECT_EQ(a.Get(i), 0) << "index " << i;
  }
}

TEST(ResetArrayTest, SetOverwritesPreviousValue) {
  ResetArray<int> a(4);
  a.Set(1, 10);
  a.Set(1, 20);
  EXPECT_TRUE(a.Has(1));
  EXPECT_EQ(a.Get(1), 20);
}

TEST(ResetArrayTest, StoresZeroAsAPresentValue) {
  // Has() must distinguish "absent" from "present but equal to T()".
  ResetArray<int> a(4);
  a.Set(0, 0);
  EXPECT_TRUE(a.Has(0));
  EXPECT_EQ(a.Get(0), 0);
}

TEST(ResetArrayTest, ResetClearsEveryIndex) {
  ResetArray<int> a(4);
  for (int i = 0; i < 4; i++) a.Set(i, i + 1);
  a.Reset();
  for (int i = 0; i < 4; i++) {
    EXPECT_FALSE(a.Has(i)) << "index " << i;
    EXPECT_EQ(a.Get(i), 0) << "index " << i;
  }
}

TEST(ResetArrayTest, IsReusableAfterReset) {
  ResetArray<int> a(4);
  a.Set(0, 1);
  a.Reset();
  a.Set(0, 2);
  EXPECT_TRUE(a.Has(0));
  EXPECT_EQ(a.Get(0), 2);
  EXPECT_FALSE(a.Has(1));
}

TEST(ResetArrayTest, RepeatedResetKeepsEntriesCleared) {
  ResetArray<int> a(4);
  a.Set(0, 1);
  for (int i = 0; i < 100; i++) a.Reset();
  EXPECT_FALSE(a.Has(0));
  a.Set(0, 5);
  EXPECT_EQ(a.Get(0), 5);
}

TEST(ResetArrayTest, GenerationWrapAroundDoesNotResurrectStaleEntries) {
  // The generation counter (`count`) is 32 bits, so it eventually wraps to 0.
  // Reset() must scrub the backing store at that point; otherwise an entry
  // written long ago under generation 1 would suddenly look present again.
  ResetArray<int> a(4);
  a.Set(0, 111);  // written under generation 1
  ASSERT_TRUE(a.Has(0));

  a.count = UINT32_MAX;
  a.Set(1, 222);  // written under the last generation before the wrap
  ASSERT_TRUE(a.Has(1));

  a.Reset();  // wraps: 0xFFFFFFFF + 1 == 0

  EXPECT_EQ(a.count, 1u);
  EXPECT_FALSE(a.Has(0));
  EXPECT_FALSE(a.Has(1));
  EXPECT_EQ(a.Get(0), 0);
  EXPECT_EQ(a.Get(1), 0);
}

TEST(ResetArrayTest, IsUsableAfterGenerationWrapAround) {
  ResetArray<int> a(4);
  a.count = UINT32_MAX;
  a.Reset();
  a.Set(3, 7);
  EXPECT_TRUE(a.Has(3));
  EXPECT_EQ(a.Get(3), 7);
  EXPECT_FALSE(a.Has(0));
}

TEST(ResetArrayTest, SupportsNonTrivialValueTypes) {
  ResetArray<std::string> a(3);
  EXPECT_FALSE(a.Has(0));
  EXPECT_EQ(a.Get(0), "");

  a.Set(0, "hello");
  EXPECT_TRUE(a.Has(0));
  EXPECT_EQ(a.Get(0), "hello");

  a.Reset();
  EXPECT_FALSE(a.Has(0));
  EXPECT_EQ(a.Get(0), "");
}

TEST(ResetArrayTest, ExposesConstAccessors) {
  ResetArray<int> a(2);
  a.Set(1, 9);
  const ResetArray<int>& c = a;
  EXPECT_TRUE(c.Has(1));
  EXPECT_EQ(c.Get(1), 9);
}

TEST(ResetArrayTest, SubscriptOfAnUnsetIndexIsDefaultAndSetsIt) {
  ResetArray<int> a(4);
  EXPECT_EQ(a[2], 0);
  EXPECT_TRUE(a.Has(2));
  EXPECT_FALSE(a.Has(1));
}

TEST(ResetArrayTest, SubscriptReturnsASetValue) {
  ResetArray<int> a(4);
  a.Set(3, 4);
  EXPECT_EQ(a[3], 4);
}

TEST(ResetArrayTest, SubscriptWritesThrough) {
  ResetArray<int> a(4);
  a[1] = 5;
  EXPECT_EQ(a.Get(1), 5);
  a[1] += 2;
  EXPECT_EQ(a.Get(1), 7);
}

TEST(ResetArrayTest, SubscriptForgetsTheValueFromBeforeAReset) {
  ResetArray<std::string> a(2);
  a.Set(0, "old");
  a.Reset();
  EXPECT_EQ(a[0], "");
  a[0] += "new";
  EXPECT_EQ(a.Get(0), "new");
}

// A straightforward model of what ResetArray is supposed to behave like:
// a dense array plus a presence flag per slot, cleared eagerly on Reset().
class ReferenceArray {
public:
  explicit ReferenceArray(int size) : value_(size), has_(size, false) {}
  bool Has(int i) const { return has_[i]; }
  int Get(int i) const { return has_[i] ? value_[i] : 0; }
  void Set(int i, int value) {
    value_[i] = value;
    has_[i] = true;
  }
  int& operator[](int i) {
    if (!has_[i]) Set(i, 0);
    return value_[i];
  }
  void Reset() { has_.assign(has_.size(), false); }

private:
  std::vector<int> value_;
  std::vector<bool> has_;
};

// Runs a long random operation sequence against ReferenceArray. The generation
// counter is occasionally jumped close to its maximum so that the 32-bit
// wrap-around inside Reset() is reached many times over the run; a plain
// sequence of Reset() calls would need 2^32 iterations to get there.
void RunRandomizedComparison(uint32_t seed, int size, int steps) {
  std::mt19937 rng(seed);
  ResetArray<int> actual(size);
  ReferenceArray expected(size);
  int wrap_count = 0;

  // Returns the first index where the two disagree, or -1. Kept out of the
  // assertion macros so the hot loop stays cheap.
  auto find_mismatch = [&]() -> int {
    for (int i = 0; i < size; i++) {
      if (actual.Has(i) != expected.Has(i)) return i;
      if (actual.Get(i) != expected.Get(i)) return i;
    }
    return -1;
  };

  for (int step = 0; step < steps; step++) {
    int roll = std::uniform_int_distribution<int>(0, 99)(rng);
    int i = std::uniform_int_distribution<int>(0, size - 1)(rng);

    if (roll < 50) {
      int value = std::uniform_int_distribution<int>(-1000, 1000)(rng);
      actual.Set(i, value);
      expected.Set(i, value);
    } else if (roll < 70) {
      int value = std::uniform_int_distribution<int>(-1000, 1000)(rng);
      actual[i] += value;
      expected[i] += value;
    } else if (roll < 95) {
      if (actual.count == UINT32_MAX) wrap_count++;
      actual.Reset();
      expected.Reset();
    } else if (actual.count < UINT32_MAX - 1000) {
      // Jump the generation near the wrap point. Every live entry carries a
      // much smaller generation, so this invalidates all of them exactly like
      // Reset() does. The guard keeps the jump strictly upwards: jumping down
      // onto a generation some entry still carries would resurrect it, which
      // is an artefact of the test rather than a defect in ResetArray.
      actual.count = UINT32_MAX - std::uniform_int_distribution<uint32_t>(0, 3)(rng);
      expected.Reset();
    }

    int mismatch = find_mismatch();
    ASSERT_EQ(mismatch, -1) << "seed " << seed << ", step " << step << ", index " << mismatch
                            << ": expected " << (expected.Has(mismatch) ? "present" : "absent")
                            << " value " << expected.Get(mismatch) << ", got "
                            << (actual.Has(mismatch) ? "present" : "absent") << " value "
                            << actual.Get(mismatch);
  }

  // Guards against the sequence silently never reaching the interesting path.
  EXPECT_GT(wrap_count, 0) << "the generation counter never wrapped; seed " << seed;
}

TEST(ResetArrayTest, MatchesReferenceUnderRandomOperations) {
  for (uint32_t seed = 1; seed <= 8; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    RunRandomizedComparison(seed, /*size=*/64, /*steps=*/5000);
  }
}

TEST(ResetArrayTest, MatchesReferenceUnderRandomOperationsOnASingleSlot) {
  // size 1 maximises the chance of a stale entry being observed if Reset()
  // or the wrap-around scrub is wrong.
  RunRandomizedComparison(/*seed=*/99, /*size=*/1, /*steps=*/5000);
}

}  // namespace
