#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

#include "snippets/number_theory/factorize.h"
#include "snippets/number_theory/montgomery64.h"


// The least primitive root modulo a prime p: the least g that is no q-th power mod p, that is
// g^((p - 1) / q) != 1, for any prime q dividing p - 1. Factorizing p - 1 dominates the cost.
inline uint64_t PrimitiveRoot(uint64_t p) {
  if (p == 2) return 1;
  std::vector<uint64_t> qs = Factorize(p - 1);
  qs.erase(std::unique(qs.begin(), qs.end()), qs.end());
  const Montgomery64 mg(p);
  const uint64_t one = mg.To(1);
  for (uint64_t g = 2;; g++) {
    const uint64_t x = mg.To(g);
    auto qth_power = [&](uint64_t q) { return mg.Pow(x, (p - 1) / q) == one; };
    if (std::ranges::none_of(qs, qth_power)) return g;
  }
}
