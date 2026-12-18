#pragma once

#include <bit>
#include <cstdint>
#include <vector>


// A set of integers in [0, n): a 64-ary tree of bitsets, so every operation is O(log_64 n).
class FastSet {
public:
  std::vector<std::vector<uint64_t>> data;  // data[0]: the elements; data[h + 1]: data[h][i] != 0

  FastSet(int n) {
    do {
      n = (n + 63) >> 6;
      data.push_back(std::vector<uint64_t>(n));
    } while (n > 1);
  }

  inline bool contains(int i) const { return data[0][i >> 6] >> (i & 63) & 1; }

  inline void insert(int i) {
    for (auto& words : data) {
      const uint64_t before = words[i >> 6];
      words[i >> 6] |= uint64_t(1) << (i & 63);
      if (before != 0) break;
      i >>= 6;
    }
  }

  inline void erase(int i) {
    for (auto& words : data) {
      words[i >> 6] &= ~(uint64_t(1) << (i & 63));
      if (words[i >> 6] != 0) break;
      i >>= 6;
    }
  }

  // The smallest element at least i (0 <= i), or -1 if none.
  inline int next(int i) const {
    for (int h = 0; h < (int)data.size() && (i >> 6) < (int)data[h].size(); h++) {
      const uint64_t word = data[h][i >> 6] >> (i & 63);
      if (word == 0) {
        i = (i >> 6) + 1;
        continue;
      }
      i += std::countr_zero(word);
      for (int g = h - 1; g >= 0; g--) i = i << 6 | std::countr_zero(data[g][i]);
      return i;
    }
    return -1;
  }

  // The largest element at most i (i < n), or -1 if none.
  inline int prev(int i) const {
    for (int h = 0; h < (int)data.size() && i >= 0; h++) {
      const uint64_t word = data[h][i >> 6] << (63 - (i & 63));
      if (word == 0) {
        i = (i >> 6) - 1;
        continue;
      }
      i -= std::countl_zero(word);
      for (int g = h - 1; g >= 0; g--) i = i << 6 | (63 - std::countl_zero(data[g][i]));
      return i;
    }
    return -1;
  }
};
