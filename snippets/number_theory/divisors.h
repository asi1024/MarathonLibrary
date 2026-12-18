#pragma once

#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/number_theory/factorize.h"


// The divisors of n >= 1 in ascending order: at most 1344 for n <= 10^9, and 103680 for n <= 10^18.
// After Factorize, linear in their number for each prime factor: 0.6 ms for those 103680.
inline std::vector<uint64_t> Divisors(uint64_t n) {
  std::vector<uint64_t> divisors = {1};
  for (uint64_t p : Factorize(n)) {
    // Merged with p times themselves, the values in both taken once. j never passes i.
    const size_t size = divisors.size();
    std::vector<uint64_t> merged(2 * size);
    size_t i = 0, j = 0, k = 0;
    while (i < size) {
      const uint64_t x = divisors[i], y = divisors[j] * p;
      merged[k++] = std::min(x, y);
      i += x <= y, j += y <= x;
    }
    while (j < size) merged[k++] = divisors[j++] * p;
    merged.resize(k);
    divisors = std::move(merged);
  }
  return divisors;
}
