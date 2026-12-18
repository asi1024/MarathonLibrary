#pragma once

#include <cstdint>
#include <vector>

#include <atcoder/internal_math>
#include <atcoder/math>


// C(n, k) mod m for 1 <= m < 2^31 and any n, k < 2^64, meant for an m whose prime powers are
// small: the tables of each p^e || m take O(p^e) time and 8 p^e bytes, 1 s and 800 MB for the
// prime m = 1e8 + 7. A query takes O(log_p n) steps for each prime p | m, by Granville's theorem
// on each p^e: with n_j = floor(n / p^j), k_j and r_j those of k and r = n - k, and F(x) the
// product of the 1 <= i <= x prime to p,
//   C(n, k) = p^c s^c' prod_j F(n_j mod p^e) / (F(k_j mod p^e) F(r_j mod p^e))  (mod p^e),
// c the carries of k + r in base p, c' those into the digits >= e, and s = F(p^e - 1) = -1 mod p^e
// (1 for p = 2, e >= 3). The tables of p^e hold the lifts x E + 1 - E mod m of the values, for
// E = 1 mod p^e and 0 mod m / p^e: the lift is multiplicative, so the product over all the prime
// powers is the answer mod m, with no CRT.
class BinomialCoefficient {
public:
  BinomialCoefficient(uint32_t m) : m(m), bt(m) {
    for (uint32_t p = 2, rest = m; rest > 1; p++) {
      if (uint64_t(p) * p > rest) p = rest;
      if (rest % p) continue;
      PrimePower& f = factors.emplace_back(p, 0, 1);
      while (rest % p == 0) rest /= p, f.e++, f.pe *= p;
      const uint64_t idempotent = uint64_t(m / f.pe) * atcoder::inv_mod(m / f.pe, f.pe) % m;
      auto lift = [&](uint64_t x) { return uint32_t((x * idempotent + m + 1 - idempotent) % m); };
      f.fact.resize(f.pe), f.ifact.resize(f.pe);
      f.fact[0] = 1 % m;
      for (uint32_t x = 1; x < f.pe; x++) {
        f.fact[x] = x % p ? bt.mul(f.fact[x - 1], lift(x)) : f.fact[x - 1];
      }
      f.ifact[f.pe - 1] = f.fact[f.pe - 1];  // the lift of s = 1 / s
      for (uint32_t x = f.pe - 1; x > 0; x--) {
        f.ifact[x - 1] = x % p ? bt.mul(f.ifact[x], lift(x)) : f.ifact[x];
      }
      for (uint64_t v = 0, pv = 1; v <= f.e; v++, pv = pv * p % f.pe) f.power.push_back(lift(pv));
    }
  }

  // C(n, k) mod m, 0 for k > n.
  uint32_t Get(uint64_t n, uint64_t k) const {
    if (k > n) return 0;
    uint32_t x = 1 % m;
    for (const PrimePower& f : factors) {
      // floor(n / p^j), floor(k / p^j), floor(r / p^j) for j <= len + e, 0 from j = len on, and
      // a[j] - b[j] - c[j] the carry into digit j. C(n, k) = 0 mod p^e once e carries are seen.
      uint64_t a[96], b[96], c[96];
      a[0] = n, b[0] = k, c[0] = n - k;
      int len = 0;
      uint32_t carries = 0, high = 0;
      for (; a[len] > 0 && carries < f.e; len++) {
        a[len + 1] = a[len] / f.p, b[len + 1] = b[len] / f.p, c[len + 1] = c[len] / f.p;
        carries += a[len + 1] - b[len + 1] - c[len + 1];
      }
      x = bt.mul(x, f.power[carries]);
      if (carries >= f.e) continue;
      for (uint32_t j = len + 1; j <= len + f.e; j++) a[j] = b[j] = c[j] = 0;
      for (int j = 0; j < len; j++) {
        if (uint32_t(j) >= f.e) high += a[j] - b[j] - c[j];
        const uint64_t u = a[j] - f.pe * a[j + f.e], v = b[j] - f.pe * b[j + f.e],
                       w = c[j] - f.pe * c[j + f.e];  // mod p^e
        x = bt.mul(x, bt.mul(bt.mul(f.fact[u], f.ifact[v]), f.ifact[w]));
      }
      if (high & 1) x = bt.mul(x, f.fact[f.pe - 1]);
    }
    return x;
  }

private:
  struct PrimePower {
    uint32_t p, e, pe;
    std::vector<uint32_t> fact, ifact, power;  // the lifts of F(x), 1 / F(x), p^v for v <= e
  };

  uint32_t m;
  atcoder::internal::barrett bt;
  std::vector<PrimePower> factors;
};
