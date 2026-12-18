#pragma once

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <utility>
#include <vector>

#include "snippets/number_theory/discrete_logarithm.h"


// Discrete logarithms to a primitive root g of a prime p < 2^31: Log(a) is the b in [0, p - 1)
// with g^b = a, for 0 < a < p, in O(log p) after O(p^(3/4) / sqrt(log p)) preprocessing.
//
// a = r / t mod p for some 0 < r, |t| <= sqrt(p) (Thue's lemma), found by the extended Euclidean
// algorithm on (p, a), so a table of the logs of 1, ..., sqrt(p) is enough; those of the primes
// come from one baby-step giant-step with a table shared by all of them.
class PrimeDiscreteLog {
public:
  PrimeDiscreteLog(uint32_t p, uint32_t g) : p(p), n(std::sqrt(double(p)) + 1), table(n) {
    std::vector<uint32_t> spf(n), primes;  // least prime factors
    for (uint32_t i = 2; i < n; i++) {
      if (spf[i] > 0) continue;
      primes.push_back(i);
      for (uint32_t j = i; j < n; j += i) spf[j] = spf[j] > 0 ? spf[j] : i;
    }
    if (!primes.empty()) {
      const BabyStepGiantStep bsgs(g, p, std::sqrt(double(primes.size()) * p) + 1, p - 1);
      for (const uint32_t q : primes) table[q] = bsgs.Log(q);
    }
    for (uint32_t i = 2; i < n; i++) {
      if (spf[i] < i) table[i] = (table[spf[i]] + table[i / spf[i]]) % (p - 1);
    }
  }

  uint32_t Log(uint32_t a) const {
    // t0 a = r0 and t1 a = r1 mod p, with |t1| r0 <= p: once r1 < n, also |t1| <= p / n < n.
    uint32_t r0 = p, r1 = a;
    int32_t t0 = 0, t1 = 1;
    while (r1 >= n) {
      const uint32_t q = r0 / r1;
      r0 -= q * r1, t0 -= int32_t(q) * t1;
      std::swap(r0, r1), std::swap(t0, t1);
    }
    const uint64_t log_t = table[std::abs(t1)] + (t1 < 0 ? (p - 1) / 2 : 0);  // log(-1) = (p-1)/2
    return (table[r1] + 2 * uint64_t(p - 1) - log_t) % (p - 1);
  }

private:
  uint32_t p, n;  // n - 1 = floor(sqrt(p))
  std::vector<uint32_t> table;  // table[i] = log i for 0 < i < n
};
