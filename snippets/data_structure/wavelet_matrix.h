#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>


// A static sequence of integers in [0, 2^log), each with an optional weight, for range queries on
// the values in O(log). log is that of the maximum value, so compress large values first.
//
// Example: the k-th smallest of a[l, r), and the number and the sum of those below x, for any a.
//
//   std::vector<long long> values = a;
//   std::sort(values.begin(), values.end());
//   values.erase(std::unique(values.begin(), values.end()), values.end());
//   auto id = [&](long long x) {
//     return int(std::lower_bound(values.begin(), values.end(), x) - values.begin());
//   };
//   std::vector<int> ids;
//   for (long long x : a) ids.push_back(id(x));
//   WaveletMatrix wm(ids, a);  // a: the weights, to be left out if only counting
//   long long kth = values[wm.Kth(l, r, k)];  // k from 0
//   auto [count, sum] = wm.RangeFreq(l, r, id(x));

template <class T = long long>
class WaveletMatrix {
public:
  int log;
  // Level h sorts the values stably by bit log - 1 - h, zeros first. blocks[h][i] holds bits
  // [32 i, 32 i + 32) of that level, and in its upper half the number of ones before them.
  std::vector<std::vector<uint64_t>> blocks;
  std::vector<int> zeros;
  std::vector<std::vector<T>> sums;  // sums[h][i]: the weight sum of the first i after level h

  template <class U = T>
  WaveletMatrix(std::vector<int> v, const std::vector<U>& weights = {}) {
    const int n = v.size();
    std::vector<T> w(weights.begin(), weights.end());
    log = std::bit_width(unsigned(n == 0 ? 0 : *std::max_element(v.begin(), v.end()) + 1));
    blocks.assign(log, std::vector<uint64_t>(n / 32 + 1));
    zeros.resize(log);
    if (!w.empty()) sums.assign(log, std::vector<T>(n + 1));
    std::vector<int> next_v(n);
    std::vector<T> next_w(w.size());
    for (int h = 0; h < log; h++) {
      const int b = log - 1 - h;
      for (int i = 0; i < n; i++) blocks[h][i >> 5] |= uint64_t(v[i] >> b & 1) << (i & 31);
      uint64_t ones = 0;
      for (auto& block : blocks[h]) {
        block |= ones << 32;
        ones += std::popcount(uint32_t(block));
      }
      zeros[h] = n - ones;
      for (int i = 0, zero = 0, one = zeros[h]; i < n; i++) {
        const int j = v[i] >> b & 1 ? one++ : zero++;
        next_v[j] = v[i];
        if (!w.empty()) next_w[j] = w[i];
      }
      std::swap(v, next_v);
      std::swap(w, next_w);
      for (int i = 0; i < (int)w.size(); i++) sums[h][i + 1] = sums[h][i] + w[i];
    }
  }

  // The number of ones in [0, i) of level h.
  inline int Rank1(int h, int i) const {
    const uint64_t block = blocks[h][i >> 5];
    return (block >> 32) + std::popcount(uint32_t(block) & ((1u << (i & 31)) - 1));
  }

  // The k-th smallest (0-indexed) value in [l, r), for 0 <= k < r - l.
  int Kth(int l, int r, int k) const {
    assert(0 <= k && k < r - l);
    int result = 0;
    for (int h = 0; h < log; h++) {
      const int l1 = Rank1(h, l), r1 = Rank1(h, r);
      const int l0 = l - l1, r0 = r - r1;
      if (k < r0 - l0) {
        l = l0;
        r = r0;
      } else {
        k -= r0 - l0;
        result |= 1 << (log - 1 - h);
        l = zeros[h] + l1;
        r = zeros[h] + r1;
      }
    }
    return result;
  }

  // The number and the weight sum of the values less than upper in [l, r).
  std::pair<int, T> RangeFreq(int l, int r, int upper) const {
    if (upper <= 0) return {0, T(0)};
    upper = std::min(upper, (1 << log) - 1);
    int count = 0;
    T sum = 0;
    for (int h = 0; h < log; h++) {
      const int l1 = Rank1(h, l), r1 = Rank1(h, r);
      const int l0 = l - l1, r0 = r - r1;
      if (upper >> (log - 1 - h) & 1) {
        count += r0 - l0;
        if (!sums.empty()) sum += sums[h][r0] - sums[h][l0];
        l = zeros[h] + l1;
        r = zeros[h] + r1;
      } else {
        l = l0;
        r = r0;
      }
    }
    return {count, sum};
  }
};
