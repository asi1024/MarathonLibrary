#pragma once

#include <bit>
#include <cmath>
#include <cstdint>
#include <numeric>
#include <vector>

#include <atcoder/math>


// Discrete logarithms to a base x coprime to m < 2^32: Log(y) is the least k >= 0 with
// x^k = y mod m, or -1, searched below bound rounded up to a multiple of steps (bound = m, or the
// order of x, misses none). The baby steps x^0, ..., x^(steps - 1) go into a hash table once in
// O(steps), and each Log takes at most ceil(bound / steps) giant steps.
class BabyStepGiantStep {
public:
  BabyStepGiantStep(uint64_t x, uint64_t m, uint64_t steps, uint64_t bound)
      : m(m), steps(steps), bound(bound), bits(std::bit_width(2 * steps - 1)),
        table(size_t(1) << bits, EMPTY) {
    uint64_t v = 1 % m;
    for (uint64_t j = 0; j < steps; j++, v = v * x % m) {
      uint64_t& e = table[Find(v)];
      if (e == EMPTY) e = j << 32 | v;  // the least j for each value
    }
    giant = atcoder::inv_mod(v, m);
  }

  int64_t Log(uint64_t y) const {
    y %= m;
    for (uint64_t i = 0; i * steps < bound; i++, y = y * giant % m) {
      const uint64_t e = table[Find(y)];
      if (e != EMPTY) return i * steps + (e >> 32);
    }
    return -1;
  }

private:
  static constexpr uint64_t EMPTY = ~uint64_t(0);  // no residue is 2^32 - 1
  uint64_t m, steps, bound, giant;
  int bits;
  std::vector<uint64_t> table;  // j << 32 | x^j, open addressing, at most half full

  size_t Find(uint64_t v) const {
    size_t i = v * 0x9e3779b97f4a7c15 >> (64 - bits);
    while (table[i] != EMPTY && uint32_t(table[i]) != v) i = (i + 1) & (table.size() - 1);
    return i;
  }
};

// The least k >= 0 with x^k = y mod m, or -1, for any 0 <= x, y < m < 2^32 (0^0 = 1), in
// O(sqrt(m)). While d = gcd(x, m) > 1, either k = 0 or x^(k - 1) (x / d) = y / d mod m / d;
// then x is invertible and baby-step giant-step solves c x^k = y.
inline int64_t DiscreteLog(uint64_t x, uint64_t y, uint64_t m) {
  uint64_t c = 1 % m;
  int64_t k = 0;
  for (uint64_t d; (d = std::gcd(x, m)) > 1; k++) {
    if (y == c) return k;
    if (y % d) return -1;
    y /= d, m /= d, c = c * (x / d) % m;
  }
  const uint64_t steps = std::sqrt(double(m)) + 1;
  const int64_t log = BabyStepGiantStep(x, m, steps, m).Log(y * atcoder::inv_mod(c, m) % m);
  return log < 0 ? -1 : k + log;
}
