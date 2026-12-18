#pragma once

#include <bit>
#include <cstdint>
#include <vector>


// A basis of the intersection of the subspaces U and V of F_2^64 that u and v span, by the
// Zassenhaus algorithm, in O((|u| + |v|) 64): 2.5 us for bases of 30 vectors each in F_2^30. The
// pairs (x, x) for x in u and (y, 0) for y in v span the pairs (s + t, s) for s in U and t in V,
// of which those with s + t = 0 are the (0, s) for s in both. Each pair is reduced by the leading
// bits of the first halves kept; one whose first half vanishes has its second half reduced in turn
// by those kept, so that they stay independent even if u or v is not.
inline std::vector<uint64_t> SubspaceIntersection(const std::vector<uint64_t>& u,
                                                  const std::vector<uint64_t>& v) {
  uint64_t first[64] = {}, second[64] = {}, common[64] = {};
  auto insert = [&](uint64_t x, uint64_t y) {
    while (x) {
      const int b = std::bit_width(x) - 1;
      if (first[b] == 0) {
        first[b] = x, second[b] = y;
        return;
      }
      x ^= first[b], y ^= second[b];
    }
    while (y) {
      const int b = std::bit_width(y) - 1;
      if (common[b] == 0) {
        common[b] = y;
        return;
      }
      y ^= common[b];
    }
  };
  for (uint64_t x : u) insert(x, x);
  for (uint64_t y : v) insert(y, 0);
  std::vector<uint64_t> basis;
  for (uint64_t z : common) {
    if (z) basis.push_back(z);
  }
  return basis;
}
