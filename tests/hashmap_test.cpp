#include <gtest/gtest.h>

// containers.h relies on the prelude of main.cpp for the standard headers.
#include <cstdint>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "snippets/containers.h"

namespace {

// Keys are 64 bit but only the low bits choose the bucket, so a key and the
// same key plus 2^32 always land together. Anything that truncated the key to
// 32 bits would confuse the two.
constexpr uint64_t kHighBit = 1ULL << 32;

// ---------------------------------------------------------------------------
// Behaviour shared by both collision policies.
// ---------------------------------------------------------------------------

template <typename Map>
class HashMapCommonTest : public testing::Test {};

using MapTypes = testing::Types<HashMap<int, 8>, HashMap<int, 8, 1>>;
TYPED_TEST_SUITE(HashMapCommonTest, MapTypes);

TYPED_TEST(HashMapCommonTest, IsEmptyAfterConstruction) {
  TypeParam map;
  for (uint64_t key = 0; key < 16; key++) {
    auto [found, value] = map.Get(key);
    EXPECT_FALSE(found) << "key " << key;
    EXPECT_EQ(value, 0) << "key " << key;
  }
}

TYPED_TEST(HashMapCommonTest, SetMakesValueVisible) {
  TypeParam map;
  map.Set(3, 42);
  auto [found, value] = map.Get(3);
  EXPECT_TRUE(found);
  EXPECT_EQ(value, 42);
}

TYPED_TEST(HashMapCommonTest, SetOverwritesTheSameKey) {
  TypeParam map;
  map.Set(3, 42);
  map.Set(3, 43);
  auto [found, value] = map.Get(3);
  EXPECT_TRUE(found);
  EXPECT_EQ(value, 43);
}

TYPED_TEST(HashMapCommonTest, KeysInDistinctBucketsCoexist) {
  TypeParam map;
  for (uint64_t key = 0; key < 8; key++) map.Set(key, static_cast<int>(key) * 10);
  for (uint64_t key = 0; key < 8; key++) {
    auto [found, value] = map.Get(key);
    EXPECT_TRUE(found) << "key " << key;
    EXPECT_EQ(value, static_cast<int>(key) * 10) << "key " << key;
  }
}

TYPED_TEST(HashMapCommonTest, StoresZeroKeyAndZeroValue) {
  TypeParam map;
  map.Set(0, 0);
  auto [found, value] = map.Get(0);
  EXPECT_TRUE(found);
  EXPECT_EQ(value, 0);
}

TYPED_TEST(HashMapCommonTest, HandlesTheHighestKey) {
  TypeParam map;
  map.Set(UINT64_MAX, 7);
  auto [found, value] = map.Get(UINT64_MAX);
  EXPECT_TRUE(found);
  EXPECT_EQ(value, 7);
}

TYPED_TEST(HashMapCommonTest, ResetClearsEveryBucket) {
  TypeParam map;
  for (uint64_t key = 0; key < 8; key++) map.Set(key, static_cast<int>(key) + 1);
  map.Reset();
  for (uint64_t key = 0; key < 8; key++) {
    auto [found, value] = map.Get(key);
    EXPECT_FALSE(found) << "key " << key;
    EXPECT_EQ(value, 0) << "key " << key;
  }
}

TYPED_TEST(HashMapCommonTest, IsReusableAfterReset) {
  TypeParam map;
  map.Set(3, 42);
  map.Reset();
  map.Set(3, 43);
  auto [found, value] = map.Get(3);
  EXPECT_TRUE(found);
  EXPECT_EQ(value, 43);
}

TYPED_TEST(HashMapCommonTest, GenerationWrapAroundDoesNotResurrectEntries) {
  // The underlying ResetArray tags every bucket with a 32-bit generation
  // (`data.count`) that eventually wraps. An entry written long ago must not
  // become visible again.
  TypeParam map;
  map.Set(3, 111);  // written under generation 1
  ASSERT_TRUE(map.Get(3).first);

  map.data.count = UINT32_MAX;
  map.Set(4, 222);
  ASSERT_TRUE(map.Get(4).first);

  map.Reset();  // wraps: 0xFFFFFFFF + 1 == 0

  EXPECT_EQ(map.data.count, 1u);
  EXPECT_FALSE(map.Get(3).first);
  EXPECT_FALSE(map.Get(4).first);
}

// ---------------------------------------------------------------------------
// MAX_PROBE = 1: a colliding Set evicts.
// ---------------------------------------------------------------------------

// Running out of probes is not checked: Get() reports a miss and Set() takes
// the last probed slot. The asserts in containers.h that would catch it are
// commented out, so these are the behaviours to rely on.
TEST(HashMapProbeOneTest, MissOnAnOccupiedBucketReportsAbsent) {
  HashMap<int, 8, 1> map;
  map.Set(3, 42);
  auto [found, value] = map.Get(11);  // 11 & 7 == 3, and the window is one slot
  EXPECT_FALSE(found);
  EXPECT_EQ(value, 0);
}

TEST(HashMapProbeOneTest, CollidingKeyEvictsThePreviousOne) {
  HashMap<int, 8, 1> map;
  map.Set(3, 42);
  map.Set(11, 43);  // 11 & 7 == 3

  EXPECT_EQ(map.Get(11), std::make_pair(true, 43));

  auto [found_old, value_old] = map.Get(3);
  EXPECT_FALSE(found_old) << "a probe budget of 1 must evict, not probe";
  EXPECT_EQ(value_old, 0);
}

// ---------------------------------------------------------------------------
// The default MAX_PROBE: a colliding Set probes forward.
// ---------------------------------------------------------------------------

TEST(HashMapTest, UsesTheDefaults) {
  HashMap<int> map;  // SIZE defaults to 1 << 16, MAX_PROBE to 8
  map.Set(123456, 7);
  EXPECT_TRUE(map.Get(123456).first);
  EXPECT_EQ(map.Get(123456).second, 7);
  EXPECT_FALSE(map.Get(123456 + (1 << 16)).first);  // same bucket, never stored
  EXPECT_FALSE(map.Get(123457).first);              // a different bucket
}

TEST(HashMapTest, CollidingKeysCoexist) {
  HashMap<int, 8> map;
  map.Set(3, 42);
  map.Set(11, 43);  // 11 & 7 == 3, lands in the next bucket

  auto [found_first, value_first] = map.Get(3);
  EXPECT_TRUE(found_first) << "probing must keep the earlier key reachable";
  EXPECT_EQ(value_first, 42);

  auto [found_second, value_second] = map.Get(11);
  EXPECT_TRUE(found_second);
  EXPECT_EQ(value_second, 43);
}

TEST(HashMapTest, KeysDifferingOnlyAboveBit32Coexist) {
  HashMap<int, 8> map;
  map.Set(3, 42);
  map.Set(3 + kHighBit, 43);  // identical low 32 bits, so the same bucket

  EXPECT_EQ(map.Get(3), std::make_pair(true, 42));
  EXPECT_EQ(map.Get(3 + kHighBit), std::make_pair(true, 43));
}

TEST(HashMapTest, ProbedKeyIsStillUpdatedInPlace) {
  HashMap<int, 8> map;
  map.Set(3, 42);
  map.Set(11, 43);
  map.Set(11, 44);  // must find 11 at its probed slot, not insert a second copy

  EXPECT_EQ(map.Get(11), std::make_pair(true, 44));
  EXPECT_EQ(map.Get(3), std::make_pair(true, 42));

  // Exactly two buckets are in use.
  int occupied = 0;
  for (int i = 0; i < 8; i++) occupied += map.data.Has(i);
  EXPECT_EQ(occupied, 2);
}

TEST(HashMapTest, ManyCollidingKeysAllCoexist) {
  HashMap<int, 16> map;  // MAX_PROBE defaults to 8
  for (uint64_t n = 0; n < 8; n++) map.Set(3 + n * 16, static_cast<int>(n));
  for (uint64_t n = 0; n < 8; n++) {
    auto [found, value] = map.Get(3 + n * 16);
    EXPECT_TRUE(found) << "n " << n;
    EXPECT_EQ(value, static_cast<int>(n)) << "n " << n;
  }
}

TEST(HashMapTest, ProbeWrapsAroundTheEndOfTheTable) {
  HashMap<int, 8> map;
  map.Set(7, 70);   // bucket 7, the last one
  map.Set(15, 71);  // 15 & 7 == 7, must wrap to bucket 0

  EXPECT_EQ(map.Get(7), std::make_pair(true, 70));
  EXPECT_EQ(map.Get(15), std::make_pair(true, 71));
  EXPECT_TRUE(map.data.Has(0)) << "the probe should have wrapped to bucket 0";
}

TEST(HashMapTest, DoesNotConfuseKeysThatDifferOnlyAboveBit32) {
  HashMap<int, 8> map;
  map.Set(3, 42);
  auto [found, value] = map.Get(3 + kHighBit);
  EXPECT_FALSE(found) << "the high half of the key must be compared too";
  EXPECT_EQ(value, 0);
}

TEST(HashMapTest, KeepsTheHighHalfOfTheKeyIntact) {
  HashMap<int, 8> map;
  const uint64_t key = 0xDEADBEEF00000003ULL;
  map.Set(key, 42);
  EXPECT_TRUE(map.Get(key).first);
  EXPECT_FALSE(map.Get(key ^ kHighBit).first);
  EXPECT_FALSE(map.Get(key & 0xFFFFFFFFULL).first);
}

TEST(HashMapTest, EvictsOnceEveryProbedSlotIsTaken) {
  // MAX_PROBE = 2, so key 3 may only occupy bucket 3 or bucket 4.
  HashMap<int, 8, 2> map;
  map.Set(3, 30);
  map.Set(11, 31);  // probes to bucket 4
  ASSERT_EQ(map.Get(3), std::make_pair(true, 30));
  ASSERT_EQ(map.Get(11), std::make_pair(true, 31));

  map.Set(19, 32);  // 19 & 7 == 3; both allowed slots are taken
  EXPECT_EQ(map.Get(19), std::make_pair(true, 32));
  EXPECT_EQ(map.Get(3), std::make_pair(true, 30)) << "the first slot is kept";
  EXPECT_FALSE(map.Get(11).first) << "the last probed slot is the one evicted";
}

TEST(HashMapTest, SupportsNonTrivialValueTypes) {
  HashMap<std::string, 8> map;
  EXPECT_FALSE(map.Get(3).first);
  EXPECT_EQ(map.Get(3).second, "");

  map.Set(3, "hello");
  map.Set(11, "world");  // collides, probes forward
  EXPECT_EQ(map.Get(3).second, "hello");
  EXPECT_EQ(map.Get(11).second, "world");

  map.Reset();
  EXPECT_FALSE(map.Get(3).first);
  EXPECT_EQ(map.Get(3).second, "");
}

// ---------------------------------------------------------------------------
// Randomised comparisons.
// ---------------------------------------------------------------------------

// Builds distinct_low * high_variants keys: every group of high_variants shares
// its low 32 bits exactly, and so its bucket, differing only above bit 32 --
// a 32-bit key would make them indistinguishable. The low halves are random so
// that the groups land all over the table instead of in one crowded run, which
// would push HashMap past its probe budget for reasons unrelated to what
// the test is checking.
std::vector<uint64_t> MakeKeyPool(uint32_t distinct_low, uint32_t high_variants) {
  std::mt19937 rng(12345);
  std::vector<uint64_t> pool;
  pool.reserve(distinct_low * high_variants);
  for (uint32_t i = 0; i < distinct_low; i++) {
    uint64_t low = rng();
    for (uint32_t h = 0; h < high_variants; h++) pool.push_back(low | (uint64_t(h) << 32));
  }
  return pool;
}

// Keys landing in distinct buckets of a `size`-bucket table, still differing in
// their high halves. A window of one slot is enough for these, so a map built
// with MAX_PROBE = 1 stays exact over them.
std::vector<uint64_t> MakeDistinctBucketPool(uint32_t size, uint32_t count) {
  assert(count <= size);
  std::vector<uint64_t> pool(count);
  for (uint32_t n = 0; n < count; n++) pool[n] = n | (uint64_t(n * 7 + 1) << 32);
  return pool;
}

// A real map, exact as long as probing never has to evict. Used as the
// reference for HashMap: if an eviction ever did happen the entry would go
// missing and the comparison would fail rather than pass quietly.
class ReferenceMap {
public:
  std::pair<bool, int> Get(uint64_t key) const {
    auto it = map_.find(key);
    if (it == map_.end()) return {false, 0};
    return {true, it->second};
  }

  void Set(uint64_t key, int value) { map_[key] = value; }

  void Reset() { map_.clear(); }

private:
  std::unordered_map<uint64_t, int> map_;
};

// Drives `actual` and `expected` through the same random operation sequence and
// compares every key in the pool after each step. The generation is jumped near
// its maximum now and then so that the wrap-around inside Reset() is reached.
template <typename Map, typename Reference>
void RunRandomizedComparison(uint32_t seed, const std::vector<uint64_t>& pool, int steps) {
  std::mt19937 rng(seed);
  Map actual;
  Reference expected;
  int wrap_count = 0;

  auto find_mismatch = [&]() -> int64_t {
    for (size_t n = 0; n < pool.size(); n++) {
      if (actual.Get(pool[n]) != expected.Get(pool[n])) return n;
    }
    return -1;
  };

  for (int step = 0; step < steps; step++) {
    int roll = std::uniform_int_distribution<int>(0, 99)(rng);
    uint64_t key = pool[std::uniform_int_distribution<size_t>(0, pool.size() - 1)(rng)];

    if (roll < 70) {
      int value = std::uniform_int_distribution<int>(-1000, 1000)(rng);
      actual.Set(key, value);
      expected.Set(key, value);
    } else if (roll < 95) {
      if (actual.data.count == UINT32_MAX) wrap_count++;
      actual.Reset();
      expected.Reset();
    } else if (actual.data.count < UINT32_MAX - 1000) {
      // Every live entry carries a much smaller generation, so the jump
      // invalidates all of them exactly like Reset(). The guard keeps the jump
      // strictly upwards; jumping down onto a generation an entry still carries
      // would resurrect it, which is an artefact of the test.
      actual.data.count = UINT32_MAX - std::uniform_int_distribution<uint32_t>(0, 3)(rng);
      expected.Reset();
    }

    int64_t mismatch = find_mismatch();
    ASSERT_EQ(mismatch, -1) << "seed " << seed << ", step " << step << ", pool index " << mismatch;
  }

  EXPECT_GT(wrap_count, 0) << "the generation counter never wrapped; seed " << seed;
}

TEST(HashMapProbeOneTest, MatchesARealMapWhileEveryKeyOwnsItsBucket) {
  // With one probe there is no room for a collision, so the map is exact only
  // as long as the keys keep to their own buckets.
  const std::vector<uint64_t> pool = MakeDistinctBucketPool(/*size=*/16, /*count=*/12);
  for (uint32_t seed = 1; seed <= 8; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    RunRandomizedComparison<HashMap<int, 16, 1>, ReferenceMap>(seed, pool, /*steps=*/5000);
  }
}

TEST(HashMapTest, MatchesARealMapUnderRandomOperations) {
  const std::vector<uint64_t> pool = MakeKeyPool(/*distinct_low=*/32, /*high_variants=*/2);
  for (uint32_t seed = 1; seed <= 8; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    RunRandomizedComparison<HashMap<int, 1024>, ReferenceMap>(seed, pool, /*steps=*/5000);
  }
}

TEST(HashMapTest, MatchesARealMapWithEveryKeyInOneBucket) {
  // Eight keys sharing their low 32 bits all start at the same bucket, which is
  // exactly the default MAX_PROBE: the worst chain the map still handles
  // exactly. One more key here and it would have to evict.
  const std::vector<uint64_t> pool = MakeKeyPool(/*distinct_low=*/1, /*high_variants=*/8);
  for (uint32_t seed = 1; seed <= 4; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    RunRandomizedComparison<HashMap<int, 32>, ReferenceMap>(seed, pool, /*steps=*/5000);
  }
}

}  // namespace
