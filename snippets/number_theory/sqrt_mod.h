#pragma once

#include <cstdint>

#include <atcoder/math>


// Some x with x^2 = y mod a prime p < 2^31, for any y, or -1 if there is none, by Cipolla in
// O(log p): for a with w = a^2 - y a non-residue, x = (a + sqrt(w))^((p + 1) / 2) in F_p(sqrt(w)).
inline int64_t SqrtMod(uint64_t y, uint64_t p) {
  y %= p;
  if (y < 2 || p == 2) return y;
  if (atcoder::pow_mod(y, (p - 1) / 2, p) != 1) return -1;
  uint64_t a = 0, w;
  do {
    a++, w = (a * a + p - y) % p;
  } while (atcoder::pow_mod(w, (p - 1) / 2, p) != int64_t(p - 1));
  uint64_t x0 = 1, x1 = 0, b0 = a, b1 = 1;  // x0 + x1 sqrt(w) and b0 + b1 sqrt(w)
  for (uint64_t e = (p + 1) / 2; e > 0; e >>= 1) {
    if (e & 1) {
      const uint64_t t = (x0 * b0 + x1 * b1 % p * w) % p;
      x1 = (x0 * b1 + x1 * b0) % p, x0 = t;
    }
    const uint64_t t = (b0 * b0 + b1 * b1 % p * w) % p;
    b1 = 2 * b0 * b1 % p, b0 = t;
  }
  return x0;
}
