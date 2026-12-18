#pragma once

#include <array>
#include <bit>
#include <cassert>
#include <cstdint>


// A deque in a ring buffer of CAPACITY elements, a power of two; only assert() checks that it fits.
// The elements are in the object itself, so make a large one static.
template <typename T, uint32_t CAPACITY>
class Deque {
public:
  static_assert(std::has_single_bit(CAPACITY));
  static constexpr uint32_t MASK = CAPACITY - 1;

  std::array<T, CAPACITY> data;
  uint32_t h = 0, t = 0;

  inline bool empty() const { return h == t; }
  inline bool full() const { return t - h == CAPACITY; }
  inline int size() const { return t - h; }
  inline void clear() { h = t = 0; }
  inline const T& front() const { assert(!empty()); return data[h & MASK]; }
  inline const T& back() const { assert(!empty()); return data[(t - 1) & MASK]; }
  inline const T& operator[](uint32_t i) const { assert(i < t - h); return data[(h + i) & MASK]; }
  inline void push_front(const T& value) { assert(!full()); data[--h & MASK] = value; }
  inline void push_back(const T& value) { assert(!full()); data[t++ & MASK] = value; }
  inline T pop_front() { assert(!empty()); return data[h++ & MASK]; }
  inline T pop_back() { assert(!empty()); return data[--t & MASK]; }
};
