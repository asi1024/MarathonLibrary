#pragma once

#include <bit>
#include <cstdint>
#include <utility>

#include "snippets/data_structure/reset_array.h"


// A hash table of SIZE slots, a power of two, that may forget: if the MAX_PROBE slots from
// key & MASK on all hold other keys, the last one is overwritten without notice. [] inserts T() for
// a key not there, even to read it. Keys must be hashes, as their low bits are used as they are.
// Reset() forgets everything in O(1).
//
// Example: a cache of scores by the hash of a state.
//
//   HashMap<int, 1 << 20> cache;
//   int& score = cache[hash];  // 0 if not there
//   if (score == 0) score = Evaluate();

template <typename T, uint32_t SIZE = 1 << 16, uint32_t MAX_PROBE = 8>
class HashMap {
public:
  static_assert(std::has_single_bit(SIZE));
  static constexpr uint32_t MASK = SIZE - 1;

  ResetArray<std::pair<uint64_t, T>> data;
  HashMap() : data(SIZE) {}

  inline T& operator[](uint64_t key) {
    uint32_t i = key & MASK;
    for (uint32_t probe = 1; probe < MAX_PROBE; probe++) {
      if (!data.Has(i) || data.Get(i).first == key) break;
      i = (i + 1) & MASK;
    }
    auto& [k, value] = data[i];
    if (k != key) {
      k = key;
      value = T();
    }
    return value;
  }

  inline void Reset() { data.Reset(); }
};
