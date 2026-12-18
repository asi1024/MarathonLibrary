#pragma once

#include <cstdint>


// a^^b mod m, the tower a^a^...^a of b copies of a (1 for b = 0, and 0^0 = 1), for m <= 2^31, in
// O(sqrt(m)) by the chain m, phi(m), phi(phi(m)), ..., 1 of at most 2 log2(m) moduli.
//
// Values are kept as R_m(v) = v if v < m, else v mod m + m, which R_m(R_m(u) R_m(v)) = R_m(u v)
// preserves; and a^e = a^R_phi(m)(e) mod m, as an exponent of at least phi(m) is at least every
// exponent in the factorization of m.
inline uint64_t TetrationMod(uint64_t a, uint64_t b, uint64_t m) {
  auto rec = [a](auto& rec, uint64_t b, uint64_t m) -> uint64_t {
    if (b == 0) return 1;
    if (m == 1) return a > 0 || b % 2 == 0;  // R_1(a^^b): whether a^^b > 0
    uint64_t phi = m, x = m;
    for (uint64_t q = 2; q * q <= x; q++) {
      if (x % q) continue;
      phi -= phi / q;
      while (x % q == 0) x /= q;
    }
    if (x > 1) phi -= phi / x;
    auto reduce = [m](uint64_t v) { return v < m ? v : v % m + m; };
    uint64_t v = 1, base = reduce(a);
    for (uint64_t e = rec(rec, b - 1, phi); e > 0; e >>= 1, base = reduce(base * base)) {
      if (e & 1) v = reduce(v * base);
    }
    return v;
  };
  return rec(rec, b, m) % m;
}
