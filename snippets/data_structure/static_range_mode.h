#pragma once

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>


// Modes of ranges of a static sequence of integers in [0, m), in O(sqrt(n)) per query after
// O(n sqrt(n) + m) precomputation. Compress large values first.
class StaticRangeMode {
public:
  int block, blocks;
  std::vector<int> values;
  std::vector<int> starts;     // starts[x]: where value x begins in positions
  std::vector<int> positions;  // the indices sorted by (value, index)
  std::vector<int> slots;      // slots[i]: where index i is in positions
  std::vector<std::pair<int, int>> modes;  // modes[i * blocks + j]: {mode, count} of blocks [i, j]

  StaticRangeMode(const std::vector<int>& v) : values(v) {
    const int n = v.size(), m = n == 0 ? 0 : *std::max_element(v.begin(), v.end()) + 1;
    block = std::max(1, int(std::sqrt(n)));
    blocks = (n + block - 1) / block;
    starts.assign(m + 1, 0);
    for (int x : v) starts[x + 1]++;
    for (int x = 0; x < m; x++) starts[x + 1] += starts[x];
    positions.resize(n);
    slots.resize(n);
    std::vector<int> counts(starts.begin(), starts.end() - 1);
    for (int i = 0; i < n; i++) {
      slots[i] = counts[v[i]]++;
      positions[slots[i]] = i;
    }
    modes.resize(blocks * blocks);
    std::fill(counts.begin(), counts.end(), 0);
    for (int i = 0; i < blocks; i++) {
      std::pair<int, int> best = {0, 0};
      for (int j = i; j < blocks; j++) {
        for (int k = j * block; k < std::min(n, (j + 1) * block); k++) {
          if (++counts[v[k]] > best.second) best = {v[k], counts[v[k]]};
        }
        modes[i * blocks + j] = best;
      }
      for (int k = i * block; k < n; k++) counts[v[k]] = 0;
    }
  }

  // {a mode, its count} of [l, r), for l < r.
  std::pair<int, int> Mode(int l, int r) const {
    const int bl = (l + block - 1) / block, br = r / block;
    std::pair<int, int> best = {values[l], 0};
    int left_end = r, right_begin = r;
    if (bl < br) {
      best = modes[bl * blocks + br - 1];
      left_end = bl * block;
      right_begin = br * block;
    }
    // The first occurrence in [l, r) of a value counts it forward, and the last one backward.
    for (int i = l; i < left_end; i++) {
      const int x = values[i];
      while (slots[i] + best.second < starts[x + 1] && positions[slots[i] + best.second] < r) {
        best = {x, best.second + 1};
      }
    }
    for (int i = right_begin; i < r; i++) {
      const int x = values[i];
      while (slots[i] - best.second >= starts[x] && positions[slots[i] - best.second] >= l) {
        best = {x, best.second + 1};
      }
    }
    return best;
  }
};
