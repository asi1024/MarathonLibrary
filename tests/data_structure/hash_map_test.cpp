#include <gtest/gtest.h>

#include <cassert>
#include <cstdint>
#include <optional>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "snippets/data_structure/hash_map.h"

namespace {

// Keys are 64 bit but only the low bits choose the bucket, so a key and the
// same key plus 2^32 always land together. Anything that truncated the key to
// 32 bits would confuse the two.
constexpr uint64_t kHighBit = 1ULL << 32;

template <typename Map>
auto Find(const Map& map, uint64_t key) {
  using T = decltype(map.data.Get(0).second);
  uint32_t i = key & Map::MASK;
  for (uint32_t n = 0; n <= Map::MASK && map.data.Has(i); n++, i = (i + 1) & Map::MASK) {
    if (map.data.Get(i).first == key) return std::optional<T>(map.data.Get(i).second);
  }
  return std::optional<T>();
}

template <typename Map>
int Occupied(const Map& map) {
  int occupied = 0;
  for (uint32_t i = 0; i <= Map::MASK; i++) occupied += map.data.Has(i);
  return occupied;
}

// ---------------------------------------------------------------------------
// Behaviour shared by both collision policies.
// ---------------------------------------------------------------------------

template <typename Map>
class HashMapCommonTest : public testing::Test {};

using MapTypes = testing::Types<HashMap<int, 8>, HashMap<int, 8, 1>>;
TYPED_TEST_SUITE(HashMapCommonTest, MapTypes);

TYPED_TEST(HashMapCommonTest, IsEmptyAfterConstruction) {
  TypeParam map;
  for (uint64_t key = 0; key < 16; key++) EXPECT_EQ(Find(map, key), std::nullopt) << "key " << key;
  EXPECT_EQ(Occupied(map), 0);
}

TYPED_TEST(HashMapCommonTest, AbsentKeyReadsAsDefaultAndIsInserted) {
  TypeParam map;
  EXPECT_EQ(map[3], 0);
  EXPECT_EQ(Find(map, 3), 0);
  EXPECT_EQ(Occupied(map), 1);
}

TYPED_TEST(HashMapCommonTest, AssignmentMakesValueVisible) {
  TypeParam map;
  map[3] = 42;
  EXPECT_EQ(map[3], 42);
  EXPECT_EQ(Find(map, 3), 42);
}

TYPED_TEST(HashMapCommonTest, AssignmentOverwritesTheSameKey) {
  TypeParam map;
  map[3] = 42;
  map[3] = 43;
  EXPECT_EQ(map[3], 43);
  EXPECT_EQ(Occupied(map), 1);
}

TYPED_TEST(HashMapCommonTest, ReferenceWritesThrough) {
  TypeParam map;
  int& value = map[3];
  value = 7;
  map[3] += 2;
  EXPECT_EQ(Find(map, 3), 9);
}

TYPED_TEST(HashMapCommonTest, KeysInDistinctBucketsCoexist) {
  TypeParam map;
  for (uint64_t key = 0; key < 8; key++) map[key] = static_cast<int>(key) * 10;
  for (uint64_t key = 0; key < 8; key++) {
    EXPECT_EQ(Find(map, key), static_cast<int>(key) * 10) << "key " << key;
  }
}

TYPED_TEST(HashMapCommonTest, StoresZeroKeyAndZeroValue) {
  TypeParam map;
  map[0] = 0;
  EXPECT_EQ(Find(map, 0), 0);
}

TYPED_TEST(HashMapCommonTest, HandlesTheHighestKey) {
  TypeParam map;
  map[UINT64_MAX] = 7;
  EXPECT_EQ(map[UINT64_MAX], 7);
}

TYPED_TEST(HashMapCommonTest, ResetClearsEveryBucket) {
  TypeParam map;
  for (uint64_t key = 0; key < 8; key++) map[key] = static_cast<int>(key) + 1;
  map.Reset();
  for (uint64_t key = 0; key < 8; key++) EXPECT_EQ(Find(map, key), std::nullopt) << "key " << key;
}

TYPED_TEST(HashMapCommonTest, ForgetsTheValueFromBeforeAReset) {
  TypeParam map;
  map[3] = 42;
  map[0] = 41;
  map.Reset();
  EXPECT_EQ(map[3], 0);
  EXPECT_EQ(map[0], 0);
}

TYPED_TEST(HashMapCommonTest, IsReusableAfterReset) {
  TypeParam map;
  map[3] = 42;
  map.Reset();
  map[3] = 43;
  EXPECT_EQ(Find(map, 3), 43);
}

TYPED_TEST(HashMapCommonTest, GenerationWrapAroundDoesNotResurrectEntries) {
  // The underlying ResetArray tags every bucket with a 32-bit generation
  // (`data.count`) that eventually wraps. An entry written long ago must not
  // become visible again.
  TypeParam map;
  map[3] = 111;  // written under generation 1
  ASSERT_EQ(Find(map, 3), 111);

  map.data.count = UINT32_MAX;
  map[4] = 222;
  ASSERT_EQ(Find(map, 4), 222);

  map.Reset();  // wraps: 0xFFFFFFFF + 1 == 0

  EXPECT_EQ(map.data.count, 1u);
  EXPECT_EQ(Find(map, 3), std::nullopt);
  EXPECT_EQ(Find(map, 4), std::nullopt);
}

// ---------------------------------------------------------------------------
// MAX_PROBE = 1: a colliding key evicts.
// ---------------------------------------------------------------------------

TEST(HashMapProbeOneTest, CollidingKeyEvictsThePreviousOne) {
  HashMap<int, 8, 1> map;
  map[3] = 42;
  map[11] = 43;  // 11 & 7 == 3, and the window is one bucket

  EXPECT_EQ(Find(map, 11), 43);
  EXPECT_EQ(Find(map, 3), std::nullopt) << "a probe budget of 1 must evict, not probe";
}

TEST(HashMapProbeOneTest, ReadingACollidingKeyEvictsToo) {
  HashMap<int, 8, 1> map;
  map[3] = 42;
  EXPECT_EQ(map[11], 0) << "a new key starts from T(), not from the evicted value";
  EXPECT_EQ(Find(map, 3), std::nullopt);
}

// ---------------------------------------------------------------------------
// The default MAX_PROBE: a colliding key probes forward.
// ---------------------------------------------------------------------------

TEST(HashMapTest, UsesTheDefaults) {
  HashMap<int> map;  // SIZE defaults to 1 << 16, MAX_PROBE to 8
  map[123456] = 7;
  EXPECT_EQ(Find(map, 123456), 7);
  EXPECT_EQ(Find(map, 123456 + (1 << 16)), std::nullopt);  // same bucket, never stored
  EXPECT_EQ(Find(map, 123457), std::nullopt);              // a different bucket
}

TEST(HashMapTest, CollidingKeysCoexist) {
  HashMap<int, 8> map;
  map[3] = 42;
  map[11] = 43;  // 11 & 7 == 3, lands in the next bucket

  EXPECT_EQ(Find(map, 3), 42) << "probing must keep the earlier key reachable";
  EXPECT_EQ(Find(map, 11), 43);
  EXPECT_TRUE(map.data.Has(4));
}

TEST(HashMapTest, KeysDifferingOnlyAboveBit32Coexist) {
  HashMap<int, 8> map;
  map[3] = 42;
  map[3 + kHighBit] = 43;  // identical low 32 bits, so the same bucket

  EXPECT_EQ(map[3], 42);
  EXPECT_EQ(map[3 + kHighBit], 43);
}

TEST(HashMapTest, ProbedKeyIsStillUpdatedInPlace) {
  HashMap<int, 8> map;
  map[3] = 42;
  map[11] = 43;
  map[11] = 44;  // must find 11 at its probed bucket, not insert a second copy

  EXPECT_EQ(Find(map, 11), 44);
  EXPECT_EQ(Find(map, 3), 42);
  EXPECT_EQ(Occupied(map), 2);
}

TEST(HashMapTest, ManyCollidingKeysAllCoexist) {
  HashMap<int, 16> map;  // MAX_PROBE defaults to 8
  for (uint64_t n = 0; n < 8; n++) map[3 + n * 16] = static_cast<int>(n);
  for (uint64_t n = 0; n < 8; n++) {
    EXPECT_EQ(Find(map, 3 + n * 16), static_cast<int>(n)) << "n " << n;
  }
}

TEST(HashMapTest, ProbeWrapsAroundTheEndOfTheTable) {
  HashMap<int, 8> map;
  map[7] = 70;   // bucket 7, the last one
  map[15] = 71;  // 15 & 7 == 7, must wrap to bucket 0

  EXPECT_EQ(map[7], 70);
  EXPECT_EQ(map[15], 71);
  EXPECT_TRUE(map.data.Has(0)) << "the probe should have wrapped to bucket 0";
}

TEST(HashMapTest, DoesNotConfuseKeysThatDifferOnlyAboveBit32) {
  HashMap<int, 8> map;
  map[3] = 42;
  EXPECT_EQ(map[3 + kHighBit], 0) << "the high half of the key must be compared too";
  EXPECT_EQ(Find(map, 3), 42);
}

TEST(HashMapTest, KeepsTheHighHalfOfTheKeyIntact) {
  HashMap<int, 8> map;
  const uint64_t key = 0xDEADBEEF00000003ULL;
  map[key] = 42;
  EXPECT_EQ(Find(map, key), 42);
  EXPECT_EQ(Find(map, key ^ kHighBit), std::nullopt);
  EXPECT_EQ(Find(map, key & 0xFFFFFFFFULL), std::nullopt);
}

TEST(HashMapTest, EvictsOnceEveryProbedBucketIsTaken) {
  // MAX_PROBE = 2, so key 3 may only occupy bucket 3 or bucket 4.
  HashMap<int, 8, 2> map;
  map[3] = 30;
  map[11] = 31;  // probes to bucket 4
  ASSERT_EQ(Find(map, 3), 30);
  ASSERT_EQ(Find(map, 11), 31);

  map[19] = 32;  // 19 & 7 == 3; both allowed buckets are taken
  EXPECT_EQ(Find(map, 19), 32);
  EXPECT_EQ(Find(map, 3), 30) << "the first bucket is kept";
  EXPECT_EQ(Find(map, 11), std::nullopt) << "the last probed bucket is the one evicted";
}

TEST(HashMapTest, FindsAKeyInTheLastBucketOfAFullWindow) {
  HashMap<int, 8, 2> map;
  map[3] = 30;
  map[11] = 31;  // the last bucket of the window
  map[11] += 1;
  EXPECT_EQ(Find(map, 11), 32);
  EXPECT_EQ(Occupied(map), 2);
}

TEST(HashMapTest, SupportsNonTrivialValueTypes) {
  HashMap<std::string, 8> map;
  EXPECT_EQ(Find(map, 3), std::nullopt);

  map[3] = "hello";
  map[11] = "world";  // collides, probes forward
  EXPECT_EQ(map[3], "hello");
  EXPECT_EQ(map[11], "world");

  map.Reset();
  EXPECT_EQ(Find(map, 3), std::nullopt);
  EXPECT_EQ(map[3], "");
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

// Drives `actual` and `expected` through the same random operation sequence and
// compares every key in the pool after each step. The generation is jumped near
// its maximum now and then so that the wrap-around inside Reset() is reached.
template <typename Map>
void RunRandomizedComparison(uint32_t seed, const std::vector<uint64_t>& pool, int steps) {
  std::mt19937 rng(seed);
  Map actual;
  std::unordered_map<uint64_t, int> expected;
  int wrap_count = 0;

  auto find_mismatch = [&]() -> int64_t {
    for (size_t n = 0; n < pool.size(); n++) {
      auto it = expected.find(pool[n]);
      std::optional<int> value;
      if (it != expected.end()) value = it->second;
      if (Find(actual, pool[n]) != value) return n;
    }
    return -1;
  };

  for (int step = 0; step < steps; step++) {
    int roll = std::uniform_int_distribution<int>(0, 99)(rng);
    uint64_t key = pool[std::uniform_int_distribution<size_t>(0, pool.size() - 1)(rng)];

    if (roll < 50) {
      int value = std::uniform_int_distribution<int>(-1000, 1000)(rng);
      actual[key] = value;
      expected[key] = value;
    } else if (roll < 70) {
      ASSERT_EQ(actual[key], expected[key]) << "seed " << seed << ", step " << step;
    } else if (roll < 95) {
      if (actual.data.count == UINT32_MAX) wrap_count++;
      actual.Reset();
      expected.clear();
    } else if (actual.data.count < UINT32_MAX - 1000) {
      // Every live entry carries a much smaller generation, so the jump
      // invalidates all of them exactly like Reset(). The guard keeps the jump
      // strictly upwards; jumping down onto a generation an entry still carries
      // would resurrect it, which is an artefact of the test.
      actual.data.count = UINT32_MAX - std::uniform_int_distribution<uint32_t>(0, 3)(rng);
      expected.clear();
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
    RunRandomizedComparison<HashMap<int, 16, 1>>(seed, pool, /*steps=*/5000);
  }
}

TEST(HashMapTest, MatchesARealMapUnderRandomOperations) {
  const std::vector<uint64_t> pool = MakeKeyPool(/*distinct_low=*/32, /*high_variants=*/2);
  for (uint32_t seed = 1; seed <= 8; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    RunRandomizedComparison<HashMap<int, 1024>>(seed, pool, /*steps=*/5000);
  }
}

TEST(HashMapTest, MatchesARealMapWithEveryKeyInOneBucket) {
  // Eight keys sharing their low 32 bits all start at the same bucket, which is
  // exactly the default MAX_PROBE: the worst chain the map still handles
  // exactly. One more key here and it would have to evict.
  const std::vector<uint64_t> pool = MakeKeyPool(/*distinct_low=*/1, /*high_variants=*/8);
  for (uint32_t seed = 1; seed <= 4; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    RunRandomizedComparison<HashMap<int, 32>>(seed, pool, /*steps=*/5000);
  }
}

}  // namespace
