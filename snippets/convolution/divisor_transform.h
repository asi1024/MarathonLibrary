#pragma once

#include <cstdint>
#include <vector>


// Zeta and Mobius transforms of f[1..n] over multiples and over divisors, in place in
// O(n log log n), f of size n + 1 with f[0] unused. Each is one pass per prime p along the chains
// i, i p, i p^2, ...; DivisorTransform(n) sieves the primes up to n once, for any f of size at
// most n + 1. T is a modint, or any type with + - *.
class DivisorTransform {
public:
  std::vector<int> primes;

  explicit DivisorTransform(int n) {
    std::vector<char> composite(n + 1);
    if (n >= 2) primes.push_back(2);
    for (int p = 3; p <= n; p += 2) {
      if (composite[p]) continue;
      primes.push_back(p);
      for (int64_t q = int64_t(p) * p; q <= n; q += 2 * p) composite[q] = 1;
    }
  }

  // f[d] <- the sum of f[m] over the multiples m of d.
  template <class T>
  void MultipleZeta(std::vector<T>& f) const {
    const int n = f.size() - 1;
    for (int p : primes) {
      for (int i = n / p; i > 0; i--) f[i] = f[i] + f[i * p];
    }
  }

  // The inverse of MultipleZeta.
  template <class T>
  void MultipleMobius(std::vector<T>& f) const {
    const int n = f.size() - 1;
    for (int p : primes) {
      for (int i = 1; i <= n / p; i++) f[i] = f[i] - f[i * p];
    }
  }

  // f[m] <- the sum of f[d] over the divisors d of m.
  template <class T>
  void DivisorZeta(std::vector<T>& f) const {
    const int n = f.size() - 1;
    for (int p : primes) {
      for (int i = 1; i <= n / p; i++) f[i * p] = f[i * p] + f[i];
    }
  }

  // The inverse of DivisorZeta.
  template <class T>
  void DivisorMobius(std::vector<T>& f) const {
    const int n = f.size() - 1;
    for (int p : primes) {
      for (int i = n / p; i > 0; i--) f[i * p] = f[i * p] - f[i];
    }
  }
};

// c[k] = the sum of a[i] b[j] over gcd(i, j) = k, for 1 <= k <= n and a, b of size n + 1, index 0
// unused.
template <class T>
std::vector<T> GcdConvolution(std::vector<T> a, std::vector<T> b) {
  const DivisorTransform t(a.size() - 1);
  t.MultipleZeta(a);
  t.MultipleZeta(b);
  for (size_t i = 0; i < a.size(); i++) a[i] *= b[i];
  t.MultipleMobius(a);
  return a;
}

// c[k] = the sum of a[i] b[j] over lcm(i, j) = k, for 1 <= k <= n and a, b of size n + 1, index 0
// unused; pairs of lcm above n are left out.
template <class T>
std::vector<T> LcmConvolution(std::vector<T> a, std::vector<T> b) {
  const DivisorTransform t(a.size() - 1);
  t.DivisorZeta(a);
  t.DivisorZeta(b);
  for (size_t i = 0; i < a.size(); i++) a[i] *= b[i];
  t.DivisorMobius(a);
  return a;
}
