#include <benchmark/benchmark.h>

// containers.h relies on the prelude of main.cpp for the standard headers.
#include <algorithm>
#include <cstdint>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "snippets/containers.h"

namespace {

constexpr uint32_t kSize = 1 << 16;

// One benchmark iteration is a single round: `ops` random lookups, each
// followed by a store of the same key, plus the invalidation that would
// separate this round from the next one.
//
//   DirectMappedFill   the table below: HashMapMaxProbe1's layout, but
//                      invalidated with std::fill instead of a generation tag.
//   HashMapMaxProbe1   O(1) reset, and a colliding Set evicts.
//   HashMapMaxProbe8   O(1) reset, and a colliding Set probes forward.
//   UnorderedMapClear  std::unordered_map, invalidated with clear().
//
// The reported hit% is what the four cost each other: DirectMappedFill and
// HashMapMaxProbe1 lose lookups to eviction, while HashMapMaxProbe8 and
// std::unordered_map keep every key that was stored. Compare Time only within a
// (keys, ops) group, where `ops` is fixed.

// HashMap<T, SIZE, 1> without the generation trick: an eagerly cleared occupancy
// flag. `occupied` is a uint32_t rather than a bool so that the bucket layout
// matches -- with a bool the compiler emits a separate byte store and this
// baseline measures slower for reasons that have nothing to do with the reset.
// The explicit padding matches the tail the 64-bit key forces on the real slot.
template <typename T, uint32_t SIZE>
class FillHashMap {
public:
  struct Entry {
    uint64_t key;
    T value;
    uint32_t occupied;
    uint32_t padding;
  };

  std::vector<Entry> data;

  FillHashMap() : data(SIZE) {}

  inline std::pair<bool, T> Get(uint64_t key) const {
    const Entry& entry = data[key & (SIZE - 1)];
    if (!entry.occupied || entry.key != key) return {false, T()};
    return {true, entry.value};
  }

  inline void Set(uint64_t key, T value) { data[key & (SIZE - 1)] = Entry{key, value, 1, 0}; }

  inline void Reset() { std::fill(data.begin(), data.end(), Entry{}); }
};

static_assert(sizeof(FillHashMap<int, kSize>::Entry) ==
                  sizeof(std::pair<uint32_t, std::pair<uint64_t, int>>),
              "the baseline must use the same bucket size as HashMap");

// Keys are spread over the whole uint64 range: masking a dense 0..n-1 range
// with SIZE - 1 would never collide, which is not how hashes behave.
std::vector<uint64_t> MakeKeyStream(int key_space, int count) {
  std::mt19937_64 rng(20260819);
  std::vector<uint64_t> pool(key_space);
  for (uint64_t& key : pool) key = rng();

  std::uniform_int_distribution<int> dist(0, key_space - 1);
  std::vector<uint64_t> stream(count);
  for (uint64_t& key : stream) key = pool[dist(rng)];
  return stream;
}

void ReportHitRate(benchmark::State& state, int64_t hits, int ops) {
  state.SetItemsProcessed(state.iterations() * ops);
  state.counters["hit%"] = 100.0 * static_cast<double>(hits) / (state.iterations() * ops);
}

// The three ResetArray-shaped maps run the identical loop; only Reset() and the
// collision policy differ.
template <typename Map>
void RunRounds(benchmark::State& state, Map& map) {
  const int ops = state.range(1);
  const std::vector<uint64_t> stream = MakeKeyStream(state.range(0), ops);
  int64_t hits = 0;

  for (auto _ : state) {
    map.Reset();
    int64_t sum = 0;
    for (int k = 0; k < ops; k++) {
      auto [found, value] = map.Get(stream[k]);
      sum += value;
      hits += found;
      map.Set(stream[k], k);
    }
    benchmark::DoNotOptimize(sum);
    benchmark::ClobberMemory();
  }
  ReportHitRate(state, hits, ops);
}

void BM_DirectMappedFill(benchmark::State& state) {
  FillHashMap<int, kSize> map;
  RunRounds(state, map);
}

void BM_HashMapMaxProbe1(benchmark::State& state) {
  HashMap<int, kSize, 1> map;
  RunRounds(state, map);
}

void BM_HashMapMaxProbe8(benchmark::State& state) {
  HashMap<int, kSize> map;  // MAX_PROBE defaults to 8
  RunRounds(state, map);
}

void BM_UnorderedMapClear(benchmark::State& state) {
  const int key_space = state.range(0);
  const int ops = state.range(1);
  const std::vector<uint64_t> stream = MakeKeyStream(key_space, ops);
  std::unordered_map<uint64_t, int> map;
  map.reserve(key_space);  // pay the rehashing before the timed loop
  int64_t hits = 0;

  for (auto _ : state) {
    map.clear();
    int64_t sum = 0;
    for (int k = 0; k < ops; k++) {
      auto it = map.find(stream[k]);
      if (it != map.end()) {
        sum += it->second;
        hits++;
        it->second = k;
      } else {
        map.emplace(stream[k], k);
      }
    }
    benchmark::DoNotOptimize(sum);
    benchmark::ClobberMemory();
  }
  ReportHitRate(state, hits, ops);
}

// Registering per parameter combination puts the four variants of one
// (keys, ops) pair on adjacent rows. `keys` is the number of distinct keys in
// play, which against the fixed 65536 buckets sets the collision rate.
int RegisterAll() {
  for (int64_t keys : {1 << 10, 1 << 16}) {
    for (int64_t ops : {1 << 12, 1 << 16}) {
      auto add = [&](const std::string& name, void (*fn)(benchmark::State&)) {
        benchmark::RegisterBenchmark(name, fn)->Args({keys, ops})->ArgNames({"keys", "ops"});
      };
      add("DirectMappedFill", BM_DirectMappedFill);
      add("HashMapMaxProbe1", BM_HashMapMaxProbe1);
      add("HashMapMaxProbe8", BM_HashMapMaxProbe8);
      add("UnorderedMapClear", BM_UnorderedMapClear);
    }
  }
  return 0;
}

const int kRegistered = RegisterAll();

}  // namespace
