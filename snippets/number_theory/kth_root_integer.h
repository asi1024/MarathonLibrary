#pragma once

#include <cmath>
#include <cstdint>


// floor(a^(1/k)) for k >= 1, exactly: a floating-point estimate, corrected by exact powers.
inline uint64_t KthRootInteger(uint64_t a, int k) {
  if (k == 1 || a <= 1) return a;
  if (k >= 64) return 1;
  auto fits = [&](uint64_t x) {  // x^k <= a
    uint64_t p = 1;
    for (int i = 0; i < k; i++) {
      if ((unsigned __int128)p * x > a) return false;
      p *= x;
    }
    return true;
  };
  uint64_t x = std::pow(double(a), 1.0 / k);  // at most 2^32, off by at most one
  while (!fits(x)) x--;
  while (fits(x + 1)) x++;
  return x;
}
