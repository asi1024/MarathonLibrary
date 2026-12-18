#pragma once

#include <cstdint>


// Arithmetic modulo an odd n < 2^64 on Montgomery forms x R mod n, R = 2^64, all in [0, n): a
// product is three multiplications and no division.
class Montgomery64 {
public:
  uint64_t n, n_inv, r2;  // n_inv = n^-1 mod R, r2 = R^2 mod n

  explicit Montgomery64(uint64_t mod) : n(mod), n_inv(mod), r2(-(unsigned __int128)mod % mod) {
    for (int i = 0; i < 5; i++) n_inv *= 2 - n * n_inv;  // correct bits: 3, 6, ..., 96
  }

  // t R^-1 mod n for t < n R: t - m n for m = t n^-1 mod R is a multiple of R in (-n R, n R).
  inline uint64_t Reduce(unsigned __int128 t) const {
    const uint64_t hi = t >> 64, mn = (unsigned __int128)(uint64_t(t) * n_inv) * n >> 64;
    return hi >= mn ? hi - mn : hi - mn + n;
  }

  inline uint64_t To(uint64_t x) const { return Reduce((unsigned __int128)x * r2); }
  inline uint64_t From(uint64_t x) const { return Reduce(x); }
  inline uint64_t Mul(uint64_t a, uint64_t b) const { return Reduce((unsigned __int128)a * b); }
  inline uint64_t Add(uint64_t a, uint64_t b) const { return a >= n - b ? a - (n - b) : a + b; }
  inline uint64_t Sub(uint64_t a, uint64_t b) const { return a >= b ? a - b : a - b + n; }

  inline uint64_t Pow(uint64_t a, uint64_t e) const {
    uint64_t r = To(1);
    for (; e > 0; e >>= 1, a = Mul(a, a)) {
      if (e & 1) r = Mul(r, a);
    }
    return r;
  }
};
