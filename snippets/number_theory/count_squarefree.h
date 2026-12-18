#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>


// The number of squarefree integers in [1, n], n <= 1e18: the sum of mu(d) floor(n / d^2) over
// d <= sqrt(n), in O(n^(2/5) log log n), 0.1 s for n = 1e18. mu is sieved up to D ~ n^(2/5);
// the d > D are grouped by k = floor(n / d^2) <= K = n / (D + 1)^2, as the sum of M(x_k) - M(D)
// with x_k = floor(sqrt(n / k)) and M the Mertens function. M(x) = 1 - sum of M(x / j) over
// j >= 2, where x_k / j = x_(k j^2) for k j^2 <= K and the sieve covers the rest.
inline uint64_t CountSquarefree(uint64_t n) {
  auto isqrt = [](uint64_t x) {
    uint64_t r = std::sqrt(double(x));
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
  };
  const uint32_t d = std::min<double>(isqrt(n), 0.7 * std::pow(double(n), 0.4) + 1);
  const uint64_t k_max = n / (uint64_t(d) + 1) / (uint64_t(d) + 1);
  // c[i]: the distinct primes of i, plus 64 if a square divides it.
  std::vector<uint8_t> c(d + 1);
  std::vector<int32_t> mertens(d + 1);
  int64_t sum = 0;
  for (uint32_t i = 1; i <= d; i++) {
    if (i > 1 && c[i] == 0) {
      for (uint32_t j = i; j <= d; j += i) c[j]++;
      for (uint64_t j = uint64_t(i) * i; j <= d; j += uint64_t(i) * i) c[j] |= 64;
    }
    const int mu = c[i] & 64 ? 0 : c[i] & 1 ? -1 : 1;
    mertens[i] = mertens[i - 1] + mu;
    if (mu != 0) sum += mu * int64_t(n / (uint64_t(i) * i));
  }
  // m[k] = M(x_k) for k <= K, from the largest k down. x / j = (x + 1/2) rec[j] exactly.
  std::vector<int64_t> m(k_max + 1);
  std::vector<double> rec(isqrt(isqrt(n)) + 1);
  for (uint32_t j = 1; j < rec.size(); j++) rec[j] = 1.0 / j;
  for (uint64_t k = k_max; k > 0; k--) {
    const uint32_t x = isqrt(n / k), w = isqrt(x), jk = isqrt(k_max / k);
    const double half = x + 0.5;
    int64_t mx = 1;
    for (uint32_t j = 2; j <= jk; j++) mx -= m[k * j * j];
    for (uint32_t j = jk + 1; j <= x / (w + 1); j++) mx -= mertens[int(half * rec[j])];
    // The j with x / j = v <= w, by parts: mu(v) x / v - M(w) x / (w + 1).
    for (uint32_t v = 1; v <= w; v++) {
      mx -= (mertens[v] - mertens[v - 1]) * int64_t(half * rec[v]);
    }
    m[k] = mx + int64_t(mertens[w]) * (x / (w + 1));
    sum += m[k] - mertens[d];
  }
  return sum;
}
