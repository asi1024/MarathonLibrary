#pragma once

#include <cstdint>
#include <vector>


// The Stirling numbers mod a prime p < 2^15 for n, k < 2^64, 0 for k > n: First(n, k), the signed
// s(n, k) of the first kind (the coefficients of x (x - 1) ... (x - n + 1)), and Second(n, k), the
// S(n, k) of the second kind, each from one entry of their tables of n < p and a Binomial by
// Lucas, in O(log_p n). The tables take O(p^2) time and memory: 13 ms and 50 MB for p = 5000.
// - The x - i cycle mod p, and x (x - 1) ... (x - p + 1) = x^p - x, so for n = qp + r the product
//   is (x^p - x)^q x (x - 1) ... (x - r + 1), with (x^p - x)^q the sum of
//   (-1)^(q - i) C(q, i) x^(q + (p - 1) i).
// - The sum of S(n, k) x^n is x^k / ((1 - x) (1 - 2x) ... (1 - kx)), and (1 - x) ... (1 - px)
//   = 1 - x^(p - 1) mod p, so for k = ap + b it is x^(ap) (1 - x^(p - 1))^(-a) times the sum of
//   S(m, b) x^m, which for m >= 1 only depends on m mod p - 1 (b < p, so by Fermat).
class StirlingModSmallPrime {
public:
  explicit StirlingModSmallPrime(int p)
      : p(p), fact(p), ifact(p), first(p * (p + 1) / 2), second(first.size()) {
    fact[0] = 1;
    for (int i = 1; i < p; i++) fact[i] = fact[i - 1] * i % p;
    ifact[p - 1] = p - 1;  // (p - 1)! = -1 by Wilson
    for (int i = p - 1; i > 0; i--) ifact[i - 1] = ifact[i] * i % p;
    first[0] = second[0] = 1;
    for (uint32_t r = 1; r < uint32_t(p); r++) {
      const uint16_t* a = &first[(r - 1) * r / 2];  // row r - 1
      const uint16_t* c = &second[(r - 1) * r / 2];
      uint16_t* b = &first[r * (r + 1) / 2];
      uint16_t* d = &second[r * (r + 1) / 2];
      b[0] = d[0] = 0;
      for (uint32_t j = 1; j < r; j++) {
        b[j] = (a[j - 1] + (p - r + 1) * a[j]) % p;
        d[j] = (c[j - 1] + j * c[j]) % p;
      }
      b[r] = d[r] = 1;
    }
  }

  // C(n, k) mod p.
  int Binomial(uint64_t n, uint64_t k) const {
    uint64_t res = 1;
    for (; k > 0; n /= p, k /= p) {
      const uint32_t x = n % p, y = k % p;
      if (x < y) return 0;
      res = res * fact[x] * ifact[y] * ifact[x - y] % p;  // four factors < 2^16
    }
    return res;
  }

  int First(uint64_t n, uint64_t k) const {
    const uint64_t q = n / p, r = n % p;
    if (k < q) return 0;
    // k - q = (p - 1) i + j with j <= r; s(r, 0) = 0 for r > 0, so j = p - 1 instead of 0
    uint64_t i = (k - q) / (p - 1), j = (k - q) % (p - 1);
    if (j == 0 && r > 0) {
      if (i == 0) return 0;
      i--, j = p - 1;
    }
    if (j > r) return 0;
    const uint32_t v = uint32_t(Binomial(q, i)) * first[r * (r + 1) / 2 + j] % p;
    return (q - i) % 2 && v ? p - v : v;
  }

  int Second(uint64_t n, uint64_t k) const {
    if (k > n) return 0;
    const uint64_t a = k / p, b = k % p, m = n - a * p;
    if (b == 0) {  // only S(0, 0) = 1, at m = (p - 1) t, with C(a - 1 + t, t)
      if (a == 0) return n == 0;
      return m % (p - 1) ? 0 : Binomial(a - 1 + m / (p - 1), a - 1);
    }
    // m >= b >= 1: S(m - (p - 1) t, b) = S(e, b) for the c values of t that leave it >= 1, and
    // the sum of C(a - 1 + t, t) over t < c is C(a - 1 + c, a)
    const uint64_t e = (m - 1) % (p - 1) + 1, c = (m - 1) / (p - 1) + 1;
    if (e < b) return 0;
    return uint32_t(Binomial(a - 1 + c, a)) * second[e * (e + 1) / 2 + b] % p;
  }

private:
  int p;
  std::vector<uint32_t> fact, ifact;
  std::vector<uint16_t> first, second;  // s(r, j) and S(r, j) for j <= r < p at r (r + 1) / 2 + j
};
