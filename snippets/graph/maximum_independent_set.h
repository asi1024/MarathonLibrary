#pragma once

#include <bit>
#include <cstdint>
#include <vector>


// A maximum independent set among the vertices in rest, as a bitmask, of a graph on n <= 64
// vertices, adj[v] being the bitmask of the neighbours of v. A vertex of degree <= 1, or any once
// all degrees are 2, is taken; otherwise one of the largest degree d >= 3 is taken or not, so the
// time is O(1.39^n n), from T(n) = T(n - 1) + T(n - 1 - d). A maximum clique is one of the
// complement.
inline uint64_t MaximumIndependentSet(const std::vector<uint64_t>& adj, uint64_t rest = ~0ULL) {
  if (adj.size() < 64) rest &= (1ULL << adj.size()) - 1;
  uint64_t taken = 0;
  while (rest) {
    int v = -1, deg = -1;
    for (uint64_t r = rest; r; r &= r - 1) {
      const int u = std::countr_zero(r), d = std::popcount(adj[u] & rest);
      if (d <= 1 || d > deg) {
        v = u;
        deg = d;
      }
      if (d <= 1) break;
    }
    if (deg <= 2) {
      taken |= 1ULL << v;
      rest &= ~(adj[v] | 1ULL << v);
      continue;
    }
    const uint64_t with = MaximumIndependentSet(adj, rest & ~(adj[v] | 1ULL << v)) | 1ULL << v;
    const uint64_t without = MaximumIndependentSet(adj, rest & ~(1ULL << v));
    return taken | (std::popcount(with) >= std::popcount(without) ? with : without);
  }
  return taken;
}
