#pragma once


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/containers.h
template <typename T>
class ResetArray {
public:
  std::vector<std::pair<uint32_t, T>> data;
  uint32_t count = 1;
  ResetArray(int size) : data(size) {}
  inline bool Has(int i) const { return data[i].first == count; }
  inline T Get(int i) const { return Has(i) ? data[i].second : T(); }
  inline void Set(int i, T value) { data[i] = {count, value}; }
  inline void Reset() {
    if (++count == 0) {
      for (auto& e : data) e.first = 0;
      count = 1;
    }
  }
};


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/containers.h
template <typename T, uint32_t SIZE = 1 << 16, uint32_t MAX_PROBE = 8>
class HashMap {
public:
  static_assert(std::has_single_bit(SIZE));
  static constexpr uint32_t MASK = SIZE - 1;

  ResetArray<std::pair<uint64_t, T>> data;
  HashMap() : data(SIZE) {}

  inline std::pair<bool, T> Get(uint64_t key) const {
    uint32_t i = key & MASK;
    for (uint32_t probe = 0; probe < MAX_PROBE; probe++) {
      if (!data.Has(i)) return {false, T()};
      if (data.Get(i).first == key) return {true, data.Get(i).second};
      i = (i + 1) & MASK;
    }
    // assert(false);
    return {false, T()};
  }

  inline void Set(uint64_t key, T value) {
    uint32_t i = key & MASK;
    for (uint32_t probe = 1; probe < MAX_PROBE; probe++) {
      if (!data.Has(i) || data.Get(i).first == key) break;
      i = (i + 1) & MASK;
    }
    // assert(!data.Has(i) || data.Get(i).first == key);
    data.Set(i, {key, value});
  }

  inline void Reset() { data.Reset(); }
};


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/containers.h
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
  inline void push_front(const T& value) { assert(!full()); data[--h & MASK] = value; }
  inline void push_back(const T& value) { assert(!full()); data[t++ & MASK] = value; }
  inline T pop_front() { assert(!empty()); return data[h++ & MASK]; }
  inline T pop_back() { assert(!empty()); return data[--t & MASK]; }
};
