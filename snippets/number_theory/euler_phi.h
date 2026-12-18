#pragma once

#include <cstdint>

#include "snippets/number_theory/factorize.h"


// phi(n) for n >= 1, the number of x in [1, n] coprime to n: n times 1 - 1 / p for each prime p
// dividing n. a^phi(n) = 1 mod n for a coprime to n. Factorizing n dominates the cost.
inline uint64_t EulerPhi(uint64_t n) {
  uint64_t phi = n, last = 0;
  for (uint64_t p : Factorize(n)) {
    if (p != last) phi -= phi / p;
    last = p;
  }
  return phi;
}
