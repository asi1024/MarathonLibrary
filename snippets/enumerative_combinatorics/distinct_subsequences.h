#pragma once

#include <bit>
#include <cstdint>
#include <utility>
#include <vector>


// g[i]: the number of distinct subsequences of a[0, i), the empty one included, for a sequence of
// integers such as std::vector<int> or std::string, in O(n) time: 3 ms for n = 5e5. Appending a[i]
// doubles them but for those made again, from the prefix before the last a[j] = a[i]:
// g[i + 1] = 2 g[i] - g[j]. The last j of each value is kept in a hash table with linear probing,
// at most half full.
template <class mint, class S>
std::vector<mint> DistinctSubsequences(const S& a) {
  const int n = a.size(), bits = std::bit_width(2u * n);
  std::vector<std::pair<uint64_t, int>> last(1 << bits, {0, -1});  // {a[j], j}
  std::vector<mint> g(n + 1);
  g[0] = 1;
  for (int i = 0; i < n; i++) {
    const uint64_t x = a[i];
    uint64_t h = x * 0x9E3779B97F4A7C15 >> (64 - bits);
    while (last[h].second >= 0 && last[h].first != x) h = (h + 1) & ((1 << bits) - 1);
    g[i + 1] = g[i] * 2 - (last[h].second < 0 ? mint(0) : g[last[h].second]);
    last[h] = {x, i};
  }
  return g;
}
