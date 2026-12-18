#pragma once

#include <bit>
#include <cstdint>
#include <vector>

#include <atcoder/modint>


// The chromatic number of a loopless graph on n vertices, adj[v] being the bitmask of the
// neighbours of v, in O(2^n chi). With ind[s] the independent subsets of s, the sum over s of
// (-1)^(n - |s|) ind[s]^k counts the k-tuples of independent sets that cover all the vertices,
// mod 998244353: a nonzero count could be taken for zero, with a chance of about 1 / 998244353.
inline int ChromaticNumber(const std::vector<uint32_t>& adj) {
  using mint = atcoder::modint998244353;
  const int n = adj.size();
  std::vector<uint32_t> ind(1 << n);
  ind[0] = 1;
  for (uint32_t s = 1; s < ind.size(); s++) {
    const uint32_t a = s & (s - 1);
    ind[s] = ind[a] + ind[a & ~adj[std::countr_zero(s)]];
  }
  std::vector<mint> pow(1 << n, 1);
  for (int k = 0;; k++) {
    uint64_t sum[2] = {0, 0};  // by the parity of n - |s|
    for (uint32_t s = 0; s < ind.size(); s++) {
      sum[(n - std::popcount(s)) & 1] += pow[s].val();
      pow[s] *= ind[s];
    }
    if (mint(sum[0]) != mint(sum[1])) return k;
  }
}
