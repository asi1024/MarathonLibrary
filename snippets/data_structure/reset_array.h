#pragma once

#include <cstdint>
#include <utility>
#include <vector>


// An array that Reset() sets back to T() in O(1), such as the visited marks of a BFS run many
// times. [] is for writing, and Get(i) for reading.
template <typename T>
class ResetArray {
public:
  std::vector<std::pair<uint32_t, T>> data;
  uint32_t count = 1;
  ResetArray(int size) : data(size) {}
  inline bool Has(int i) const { return data[i].first == count; }
  inline T Get(int i) const { return Has(i) ? data[i].second : T(); }
  inline void Set(int i, T value) { data[i] = {count, value}; }
  inline T& operator[](int i) {
    if (!Has(i)) data[i] = {count, T()};
    return data[i].second;
  }
  inline void Reset() {
    if (++count == 0) {
      for (auto& e : data) e.first = 0;
      count = 1;
    }
  }
};
