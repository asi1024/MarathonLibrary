#pragma once

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>


// Calls f(p) for every prime p <= n in increasing order, n <= 4e9, in O(n log log n) time and
// O(sqrt n) memory: 0.1 s for n = 5e8. Bit t of byte i stands for 30 i + R[t], the numbers
// coprime to 30, so that the multiples of a prime p >= 7 on bit t are every p-th byte. Segments
// of 32 KiB fit in the L1 cache, and start as a copy of a pattern without the multiples of 7, 11,
// 13 and 17.
template <class F>
void PrimeSieve(uint32_t n, F f) {
  static constexpr uint32_t R[8] = {1, 7, 11, 13, 17, 19, 23, 29};
  constexpr uint32_t S = 1 << 15, P = 7 * 11 * 13 * 17;  // bytes of a segment, of the pattern
  if (n >= 2) f(2);
  if (n >= 3) f(3);
  if (n >= 5) f(5);
  // The primes 19 <= p <= sqrt(n), and next[8 k + t] the byte of the next multiple of the k-th
  // one on bit t, from the start of the segment.
  const uint32_t r = std::sqrt(double(n));
  std::vector<uint32_t> primes, next;
  std::vector<char> composite(r + 1);
  for (uint32_t p = 3; p <= r; p += 2) {
    if (composite[p]) continue;
    for (uint32_t q = p * p; q <= r; q += 2 * p) composite[q] = 1;
    if (p < 19) continue;
    primes.push_back(p);
    for (int t = 0; t < 8; t++) {
      uint32_t q = p * p;
      while (q % 30 != R[t]) q += 2 * p;
      next.push_back(q / 30);
    }
  }
  std::vector<uint8_t> pattern(P + S), seg(S);
  for (uint32_t i = 0; i < P + S; i++) {
    for (int t = 0; t < 8; t++) {
      const uint32_t x = 30 * i + R[t];
      if (x % 7 && x % 11 && x % 13 && x % 17) pattern[i] |= 1 << t;
    }
  }
  const uint32_t bytes = n / 30 + 1;
  for (uint32_t begin = 0; begin < bytes; begin += S) {
    const uint32_t len = std::min(bytes - begin, S);
    std::memcpy(seg.data(), pattern.data() + begin % P, S);
    if (begin == 0) seg[0] = 0xFE;  // 1 is not a prime, 7 to 17 are
    for (size_t k = 0; k < primes.size(); k++) {
      const uint32_t p = primes[k];
      for (int t = 0; t < 8; t++) {
        const uint8_t mask = ~(1 << t);
        uint32_t i = next[8 * k + t];
        for (; i + 3 * p < len; i += 4 * p) {
          seg[i] &= mask, seg[i + p] &= mask, seg[i + 2 * p] &= mask, seg[i + 3 * p] &= mask;
        }
        for (; i < len; i += p) seg[i] &= mask;
        next[8 * k + t] = i - S;
      }
    }
    // Eight bytes at a time, the first in the low bits (little-endian). The bits past n, left
    // set, end the enumeration.
    for (uint32_t i = 0; i < S; i += 8) {
      uint64_t bits;
      std::memcpy(&bits, &seg[i], 8);
      for (; bits; bits &= bits - 1) {
        const int b = std::countr_zero(bits);
        const uint32_t p = 30 * (begin + i + b / 8) + R[b % 8];
        if (p > n) return;
        f(p);
      }
    }
  }
}
