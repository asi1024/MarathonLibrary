#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>


// The number of primes up to n, for n < 2^53, in O(n^{3/4} / log n) time and O(n^{1/2}) space;
// about 10 ms for n = 1e11. Min_25's method: Lucy's sieve over the odd numbers removes the primes
// p with p^4 <= n, keeping the count at n / i only for the i still free of removed primes. Up to
// n, what is left besides the primes are products of two or three larger primes, counted from
// those i, which up to sqrt(n) are all primes.
inline int64_t CountPrimes(int64_t n) {
  if (n < 3) return n == 2;
  int64_t r = std::sqrt(double(n));
  while (r * r > n) r--;
  while ((r + 1) * (r + 1) <= n) r++;
  const int v = r, half_v = (v - 1) / 2;
  auto div = [](int64_t a, int64_t b) { return int(double(a) / b); };  // exact below 2^53
  // small[h]: the count for 2h + 1, and large[k] for n / rough[k], of the odd numbers from 3 up
  // that are prime or free of removed primes. rough: 1 and the free odd numbers up to v.
  int s = half_v + 1, removed = 0;
  std::vector<int> small(s), rough(s);
  std::vector<int64_t> large(s);
  for (int h = 0; h < s; h++) small[h] = h, rough[h] = 2 * h + 1, large[h] = (n / rough[h] - 1) / 2;
  std::vector<char> skip(v + 1);
  for (int p = 3; int64_t(p) * p * p * p <= n; p += 2) {
    if (skip[p]) continue;
    skip[p] = 1;
    for (int m = p * p; m <= v; m += 2 * p) skip[m] = 1;
    // a(x) -= a(x / p) - a(p - 1) for the x = n / i of the i still free, moved to the front; for
    // i p <= v, a(n / (i p)) is at the place of i p, small[i p / 2] - removed.
    int t = 0;
    for (int k = 0; k < s; k++) {
      const int i = rough[k];
      if (skip[i]) continue;
      const int64_t d = int64_t(i) * p;
      large[t] = large[k] - (d <= v ? large[small[d / 2] - removed] : small[(div(n, d) - 1) / 2])
                 + removed;
      rough[t++] = i;
    }
    s = t;
    // The odd x in [j p, (j + 2) p) for odd j share a(x / p) = a(j).
    for (int j = (v / p - 1) | 1; j >= p; j -= 2) {
      const int c = small[j / 2] - removed;
      for (int h = j * p / 2, e = std::min(half_v, (j + 2) * p / 2 - 1); h <= e; h++) small[h] -= c;
    }
    removed++;
  }
  // rough[1..s) are now the primes in (n^{1/4}, sqrt(n)]; besides the primes, what is left up to
  // n are products of two or three primes above n^{1/4}. Taking the counts at n / q for these q,
  // less the removed primes and the pairs q' < q, off that at n leaves the products of three,
  // q q' q'', counted 1 - (the number of distinct ones) times. They are added back as the
  // q < q', q <= q'' with q the smallest.
  int64_t count = large[0] + int64_t(s - 1) * (s - 2) / 2 + int64_t(s - 1) * removed;
  for (int k = 1; k < s; k++) count -= large[k];
  for (int l = 1; l < s; l++) {
    const int64_t q = rough[l], m = n / q;
    const int e = small[(m / q - 1) / 2] - removed;  // rough[e] <= n / q^2 < rough[e + 1]
    if (e <= l) break;
    for (int k = l + 1; k <= e; k++) count += small[(div(m, rough[k]) - 1) / 2] - removed - (l - 1);
  }
  return count + 1;
}
