#include <benchmark/benchmark.h>

// containers.h relies on the prelude of main.cpp for the standard headers.
#include <algorithm>
#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "snippets/containers.h"

namespace {

// One benchmark iteration is a single round: `ops` random accesses, plus the
// invalidation that would separate this round from the next one.
//
//   PlainSkipReset  raw std::vector<int>, invalidation skipped entirely. Not a
//                   usable implementation -- it is the floor the other two are
//                   measured against.
//   PlainFillReset  raw std::vector<int>, invalidated by clearing all `slots`
//                   entries. The obvious correct implementation.
//   ResetArray      pays a generation tag on every access, invalidates in O(1).
//
// All three run the identical index stream and do a load followed by a store at
// the same slot. The load reads a value written by an earlier round, so it
// cannot be folded into the store that follows it.

std::vector<int> MakeIndices(int size, int count) {
  std::mt19937 rng(20260819);
  std::uniform_int_distribution<int> dist(0, size - 1);
  std::vector<int> indices(count);
  for (int& index : indices) index = dist(rng);
  return indices;
}

void BM_PlainSkipReset(benchmark::State& state) {
  const int size = state.range(0);
  const int ops = state.range(1);
  const std::vector<int> indices = MakeIndices(size, ops);
  std::vector<int> array(size);

  for (auto _ : state) {
    int64_t sum = 0;
    for (int k = 0; k < ops; k++) {
      int i = indices[k];
      sum += array[i];
      array[i] = k;
    }
    benchmark::DoNotOptimize(sum);
    benchmark::DoNotOptimize(array.data());
    benchmark::ClobberMemory();
  }
  state.SetItemsProcessed(state.iterations() * ops);
}

void BM_PlainFillReset(benchmark::State& state) {
  const int size = state.range(0);
  const int ops = state.range(1);
  const std::vector<int> indices = MakeIndices(size, ops);
  std::vector<int> array(size);

  for (auto _ : state) {
    std::fill(array.begin(), array.end(), 0);
    int64_t sum = 0;
    for (int k = 0; k < ops; k++) {
      int i = indices[k];
      sum += array[i];
      array[i] = k;
    }
    benchmark::DoNotOptimize(sum);
    benchmark::DoNotOptimize(array.data());
    benchmark::ClobberMemory();
  }
  state.SetItemsProcessed(state.iterations() * ops);
}

void BM_ResetArray(benchmark::State& state) {
  const int size = state.range(0);
  const int ops = state.range(1);
  const std::vector<int> indices = MakeIndices(size, ops);
  ResetArray<int> array(size);

  for (auto _ : state) {
    array.Reset();
    int64_t sum = 0;
    for (int k = 0; k < ops; k++) {
      int i = indices[k];
      sum += array.Get(i);
      array.Set(i, k);
    }
    benchmark::DoNotOptimize(sum);
    benchmark::DoNotOptimize(array.data.data());
    benchmark::ClobberMemory();
  }
  state.SetItemsProcessed(state.iterations() * ops);
}

// Registering per parameter combination rather than per function puts the three
// variants of one (slots, ops) pair on adjacent rows. Within such a group `ops`
// is fixed, so the Time column compares the three directly.
//
// Slot counts straddle the cache hierarchy. ResetArray stores a
// pair<uint32_t, int>, so it occupies twice the memory at the same slot count.
int RegisterAll() {
  for (int64_t slots : {1 << 10, 1 << 16, 1 << 20}) {
    for (int64_t ops : {1 << 12, 1 << 16}) {
      // Args() appends "/slots:.../ops:..." to the name on its own, so the
      // registered name carries the variant only.
      auto add = [&](const std::string& name, void (*fn)(benchmark::State&)) {
        benchmark::RegisterBenchmark(name, fn)->Args({slots, ops})->ArgNames({"slots", "ops"});
      };
      add("PlainSkipReset", BM_PlainSkipReset);
      add("PlainFillReset", BM_PlainFillReset);
      add("ResetArray", BM_ResetArray);
    }
  }
  return 0;
}

const int kRegistered = RegisterAll();

}  // namespace
