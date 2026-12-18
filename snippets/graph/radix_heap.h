#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>


// Monotone priority queue with unsigned integer keys: a pushed key must not be less than the last
// popped one. push is O(1), and an entry moves at most bits(Key) times in total. An entry with key
// k is in bucket bit_width(k ^ last), so the entries of bucket 0 have the key last.
template <typename Key, typename T>
class RadixHeap {
public:
  static_assert(std::is_unsigned_v<Key> && std::numeric_limits<Key>::digits <= 64);
  static constexpr int BITS = std::numeric_limits<Key>::digits;

  std::array<std::vector<std::pair<Key, T>>, BITS + 1> buckets;
  uint64_t filled = 0;  // bit i - 1 is set iff bucket i > 0 is nonempty
  Key last = 0;
  int count = 0;

  inline bool empty() const { return count == 0; }
  inline int size() const { return count; }

  inline void push(Key key, const T& value) {
    assert(key >= last);
    const int i = std::bit_width(Key(key ^ last));
    buckets[i].push_back({key, value});
    if (i > 0) filled |= uint64_t(1) << (i - 1);
    count++;
  }

  std::pair<Key, T> pop() {
    assert(!empty());
    if (buckets[0].empty()) {
      // Move the entries of the first nonempty bucket to lower buckets, by their minimum.
      const int i = std::countr_zero(filled) + 1;
      filled ^= uint64_t(1) << (i - 1);
      last = buckets[i][0].first;
      for (const auto& [key, value] : buckets[i]) last = std::min(last, key);
      for (const auto& [key, value] : buckets[i]) push(key, value);
      count -= buckets[i].size();
      buckets[i].clear();
    }
    count--;
    const std::pair<Key, T> entry = buckets[0].back();
    buckets[0].pop_back();
    return entry;
  }
};
