#pragma once


// min of (a x + b) mod m over 0 <= x < n, for n, m >= 1 and any a, b, by Euclid on (m, a) in
// O(log m). n m must fit in 64 bits.
inline long long MinOfModOfLinear(long long n, long long m, long long a, long long b) {
  if ((a %= m) < 0) a += m;
  if ((b %= m) < 0) b += m;
  while (a > 0) {
    const long long y = a * (n - 1) + b, k = y / m;
    if (k == 0) return b;
    // The values grow by a between the k wraps, so only the first of each run counts: b, only if
    // b < a as the others are below a, and (b - i m) mod a after wrap i. Read from the last run
    // back, these start at y mod m mod a and grow by m mod a modulo a.
    n = k + (b < a), b = y % m % a;
    const long long r = m % a;
    m = a, a = r;
  }
  return b;
}
