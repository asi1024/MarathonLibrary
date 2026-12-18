#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>


// f(1) + ... + f(n) for a multiplicative function f whose values at the primes are a polynomial,
// f(p) = poly[0] + poly[1] p + ..., by Min_25's sieve in O(n^{1/2}) space: the tables in
// O(n^{3/4} / log n) time, the search O(n^{1 - eps}) in theory but about n^{3/4} in practice;
// about 0.1 s for n = 1e11 and 3 s for n = 1e13 with poly of degree 1. mint is a modint of a
// prime modulus below 2^30 and above the degree; n < 2^49.
//
// Lucy's sieve gives the sums of p^k over the primes p <= v for every v = n / i, one table per k
// over the odd numbers, kept lazily in [0, 2 mod); the values v <= 3 sqrt(n), rather than sqrt(n),
// are kept by v, as their updates are cheap runs of one subtraction. Sum then writes each k <= n
// as m q, m a product of primes up to sqrt(n) and q 1 or a larger prime, searching the m depth
// first and taking the sums over q from the tables.
//
// Example: phi(1) + ... + phi(n), as phi(p) = -1 + p and phi(p^e) = p^(e - 1) (p - 1).
//
//   using mint = atcoder::modint998244353;
//   MultiplicativeSum<mint> sum(n, {-1, 1});
//   mint result = sum.Sum([](int64_t p, int e) { return mint(p).pow(e - 1) * (p - 1); });

template <class mint>
class MultiplicativeSum {
public:
  int64_t n, y, l;  // v <= y is at small[(v - 1) / 2] and v = n / i > y at large[i], i <= l
  std::vector<int> primes;         // up to sqrt(n)
  std::vector<mint> small, large;  // the sum of poly(p) over the odd primes p <= v
  mint at_two;                     // poly(2)

  MultiplicativeSum(int64_t n, const std::vector<mint>& poly) : n(n) {
    int64_t r = std::sqrt(double(n));
    while (r * r > n) r--;
    while ((r + 1) * (r + 1) <= n) r++;
    y = 3 * r, l = n / (y + 1);
    std::vector<char> composite(r + 1);
    for (int64_t p = 2; p <= r; p++) {
      if (composite[p]) continue;
      primes.push_back(p);
      for (int64_t q = p * p; q <= r; q += p) composite[q] = 1;
    }
    const int K = poly.size();
    const int64_t half_y = (y - 1) / 2;
    // s[k][h] for v = 2h + 1 and g[k][i] for v = n / i: the sum of m^k over the odd m in [3, v]
    // that are prime or free of the primes sieved so far. First all of them, from the sums
    // ps[k] = 1^k + ... + x^k, (k + 1) ps[k] = (x + 1)^(k + 1) - 1 - sum_{j<k} C(k + 1, j) ps[j].
    std::vector s(K, std::vector<uint32_t>(half_y + 1)), g(K, std::vector<uint32_t>(l + 1));
    std::vector<std::vector<mint>> binom(K + 1, std::vector<mint>(K + 1, 1));
    std::vector<mint> inv(K + 1), ps(K), qs(K);
    for (int i = 1; i <= K; i++) {
      inv[i] = mint(i).inv();
      for (int j = 1; j < i; j++) binom[i][j] = binom[i - 1][j - 1] + binom[i - 1][j];
    }
    auto power_sums = [&](int64_t x, std::vector<mint>& sums) {
      mint pw = 1;
      for (int k = 0; k < K; k++) {
        pw *= x + 1;
        sums[k] = pw - 1;
        for (int j = 0; j < k; j++) sums[k] -= binom[k + 1][j] * sums[j];
        sums[k] *= inv[k + 1];
      }
    };
    auto init = [&](auto& a, int64_t i, int64_t v) {
      power_sums(v, ps), power_sums(v / 2, qs);
      mint two = 1;
      for (int k = 0; k < K; k++, two += two) a[k][i] = (ps[k] - two * qs[k] - 1).val();
    };
    for (int64_t h = 0; h <= half_y; h++) init(s, h, 2 * h + 1);
    for (int64_t i = 1; i <= l; i++) init(g, i, n / i);

    std::vector<double> quotient(l + 1);
    for (int64_t i = 1; i <= l; i++) quotient[i] = n / i;
    const uint32_t mod = mint::mod(), mod2 = 2 * mod;
    small.assign(half_y + 1, 0), large.assign(l + 1, 0);
    at_two = 0;
    for (int k = K - 1; k >= 0; k--) at_two = at_two * 2 + poly[k];
    for (int k = 0; k < K; k++) {
      auto &S = s[k], &G = g[k];
      for (size_t t = 1; t < primes.size(); t++) {
        // Shoup's multiplication: mul(x) = x p^k modulo mod, plus 0 or mod, for x < 2^32.
        const int64_t p = primes[t];
        const uint32_t pk = mint(p).pow(k).val(), shoup = (uint64_t(pk) << 32) / mod;
        const uint32_t c = mod2 - S[(p - 3) / 2];  // 2 mod less the value at p - 1
        auto mul = [&](uint32_t x) { return x * pk - uint32_t(uint64_t(x) * shoup >> 32) * mod; };
        auto sub = [&](uint32_t& a, uint32_t x) {
          x = a - x;
          a = int32_t(x) < 0 ? x + mod2 : x;
        };
        // a(v) -= p^k (a(v / p) - a(p - 1)) for v >= p^2, the larger v first.
        const int64_t i_max = std::min(l, n / (p * p)), i_mid = std::min(i_max, l / p);
        const double inv_p = (1 + 0x1p-50) / p;  // floor(x inv_p) = floor(x / p) for x < 2^49
        for (int64_t i = 1; i <= i_mid; i++) sub(G[i], mul(G[i * p] + c));
        for (int64_t i = i_mid + 1; i <= i_max; i++) {
          sub(G[i], mul(S[(int64_t(quotient[i] * inv_p) - 1) >> 1] + c));
        }
        // The odd v in [j p, (j + 2) p) for odd j share v / p = j or j + 1, of the same sum.
        for (int64_t j = (y / p - 1) | 1; j >= p; j -= 2) {
          const uint32_t d = mul(S[j / 2] + c);
          for (int64_t h = j * p / 2, e = std::min(half_y, (j + 2) * p / 2 - 1); h <= e; h++) {
            sub(S[h], d);
          }
        }
      }
      for (int64_t h = 0; h <= half_y; h++) small[h] += poly[k] * S[h];
      for (int64_t i = 1; i <= l; i++) large[i] += poly[k] * G[i];
    }
  }

  // The sum of poly(p) over the primes p <= v, for v = n / i.
  mint PrimeSum(int64_t v) const {
    return (v >= 2 ? at_two : 0) + (v > y ? large[n / v] : small[(v - 1) / 2]);
  }

  // f(1) + ... + f(n), given f(p, e) = f(p^e) for the primes p <= sqrt(n) and e >= 1, with
  // f(p, 1) = poly(p).
  template <class F>
  mint Sum(F f) const {
    if (n == 1) return 1;
    const int P = primes.size();
    // pre[t]: f over the primes below primes[t], less f(2) as the tables leave 2 out. leaf[t]: the
    // sum of f(p^2) - f(p) pre[t' + 1] over t' < t, p = primes[t'].
    std::vector<mint> fp(P), pre(P + 1, -f(2, 1)), leaf(P + 1);
    std::vector<int64_t> square(P + 1, INT64_MAX);
    std::vector<double> inv_p(P);
    for (int t = 0; t < P; t++) {
      const int64_t p = primes[t];
      fp[t] = f(p, 1), square[t] = p * p, inv_p[t] = (1 + 0x1p-50) / p;
      pre[t + 1] = pre[t] + fp[t];
      leaf[t + 1] = leaf[t] + f(p, 2) - fp[t] * pre[t + 1];
    }
    const uint64_t mod = mint::mod(), r64 = -mod % mod;  // r64 = 2^64 modulo mod
    // The sum of f(k) over 1 < k <= v = n / m with no prime factor below primes[j].
    auto rec = [&](auto&& self, int64_t m, int64_t v, int j) -> mint {
      mint res = (m <= l ? large[m] : small[(v - 1) / 2]) - pre[j];
      // For p^3 <= v, the k are p^(e+1) and p^e k' for k' > 1 free of the primes up to p.
      int t = j;
      for (; t < P && square[t] <= v / primes[t]; t++) {
        const int64_t p = primes[t];
        int64_t mp = m * p, w = v / p;
        for (int e = 1; w >= p; e++, mp *= p, w /= p) {
          res += f(p, e) * self(self, mp, w, t + 1) + f(p, e + 1);
        }
      }
      // For p^2 <= v < p^3, the k are p^2 and p q for the primes q in (p, v / p].
      const int t0 = t;
      unsigned __int128 sum = 0;
      for (; square[t] <= v && m * primes[t] <= l; t++) {
        sum += uint64_t(fp[t].val()) * large[m * primes[t]].val();
      }
      const double dv = v;
      for (; square[t] <= v; t++) {
        sum += uint64_t(fp[t].val()) * small[(int64_t(dv * inv_p[t]) - 1) >> 1].val();
      }
      return res + mint(uint64_t(sum >> 64) % mod * r64 + uint64_t(sum) % mod) + leaf[t] - leaf[t0];
    };
    return 1 + rec(rec, 1, n, 0);
  }
};
