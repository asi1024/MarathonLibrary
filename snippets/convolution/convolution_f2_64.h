#pragma once

#include <bit>
#include <cstdint>
#include <vector>

#if defined(__x86_64__)
#include <immintrin.h>
#define F2_64_TARGET __attribute__((target("pclmul")))
#elif defined(__aarch64__)
#include <arm_neon.h>
#define F2_64_TARGET __attribute__((target("+aes")))
#else
#define F2_64_TARGET
#endif


// The carry-less product of a and b, by PCLMULQDQ on x86-64 and PMULL on arm64. A function that
// calls it in a loop needs F2_64_TARGET too, for it to be inlined.
F2_64_TARGET inline unsigned __int128 ClMul(uint64_t a, uint64_t b) {
#if defined(__x86_64__)
  return std::bit_cast<unsigned __int128>(
      _mm_clmulepi64_si128(_mm_cvtsi64_si128(a), _mm_cvtsi64_si128(b), 0));
#elif defined(__aarch64__)
  return std::bit_cast<unsigned __int128>(vmull_p64(a, b));
#else
  unsigned __int128 p = 0;
  for (int i = 0; i < 64; i++) p ^= (unsigned __int128)(b >> i & 1 ? a : 0) << i;
  return p;
#endif
}

// a b in F_{2^64} = F_2[x] / (x^64 + x^4 + x^3 + x + 1). With x^64 = R = x^4 + x^3 + x + 1, the
// high half h of the product is h R, whose bits above x^63 are folded in once more.
F2_64_TARGET inline uint64_t MulF2_64(uint64_t a, uint64_t b) {
  const unsigned __int128 p = ClMul(a, b);
  const uint64_t hi = p >> 64, t = hi ^ hi >> 60 ^ hi >> 61 ^ hi >> 63;
  return uint64_t(p) ^ t ^ t << 1 ^ t << 3 ^ t << 4;
}

// S(x) = x^2 + x is linear on F_{2^64}, with kernel {0, 1}, so W_j = S^j vanishes on
// V_j = span(B_0, ..., B_{j-1}) of the Cantor basis, B_0 = 1 and S(B_j) = B_{j-1}, and
// W_j(B_{j'}) = B_{j'-j}. X_i, the product of W_j over the bits j of i, has degree i.

// Converts the coefficients of every block of w 2^k words of a, w words to a coefficient, from
// the basis x^i to X_i, or back, in O(|a| k log k) xors. For t a power of two,
// y = W_t(x) = x^{2^t} + x and X_{i 2^t + r}(x) = X_i(y) X_r(x): the Taylor expansion in y, with
// coefficients of degree less than 2^t, leaves a conversion in y and one in x.
F2_64_TARGET inline void NovelBasis(std::vector<uint64_t>& a, int k, int w, bool inverse) {
  if (k <= 1) return;
  const int t = std::bit_floor(unsigned(k - 1)), n = a.size();
  // Divides every block of w 2^l words by y^p = x^{2^{l-1}} + x^p, p = 2^{l-1-t}, a quarter at
  // a time: the quarter read from is not written to, and the top one is final first.
  auto divide = [&](int l) {
    const int half = w << (l - 1), d = half - (w << (l - 1 - t));
    for (int s = half; s < n; s += 2 * half) {
      for (int q = 0; q < 2; q++) {
        const int begin = s + (inverse ? q : 1 - q) * half / 2;
        for (int i = begin; i < begin + half / 2; i++) a[i - d] ^= a[i];
      }
    }
  };
  if (!inverse) {
    for (int l = k; l > t; l--) divide(l);
  }
  NovelBasis(a, k - t, w << t, inverse);
  NovelBasis(a, t, w, inverse);
  if (inverse) {
    for (int l = t + 1; l <= k; l++) divide(l);
  }
}

// The additive FFT of Lin, Chung and Han: a[p] = f(the sum of B_j over the bits j of p) for the
// polynomial f = a[0] + a[1] x + ... of degree less than n = 2^k = |a|, or the inverse, in
// O(n log n) products and O(n log n log log n) xors. A block of 2h = 2^{j+1} coefficients in X_i,
// lo + W_j hi, is to be evaluated on u + V_{j+1}: W_j is c = W_j(u) on u + V_j and c + 1 on
// u + B_j + V_j, so the halves become lo + c hi and lo + (c + 1) hi.
F2_64_TARGET inline void AdditiveFft(std::vector<uint64_t>& a, bool inverse) {
  // u is the sum of B_{j+1+l} over the bits l of b, the index of the block, and c that of
  // B_{1+l}: from block b - 1 to b, c changes by d[t] = B_1 + ... + B_{t+1}, t = ctz(b).
  uint64_t basis[64], d[63];
  basis[63] = uint64_t(1) << 63;  // its trace is 1: S^63 takes it to 1
  for (int j = 63; j > 0; j--) basis[j - 1] = MulF2_64(basis[j], basis[j]) ^ basis[j];
  for (int t = 0; t < 63; t++) d[t] = (t > 0 ? d[t - 1] : 0) ^ basis[t + 1];
  const int n = a.size(), k = std::countr_zero(unsigned(n));
  if (!inverse) NovelBasis(a, k, 1, false);
  for (int step = 0; step < k; step++) {
    const int j = inverse ? step : k - 1 - step, h = 1 << j;
    uint64_t c = 0;
    for (int s = 0; s < n; s += 2 * h) {
      if (s > 0) c ^= d[std::countr_zero(unsigned(s >> (j + 1)))];
      uint64_t* x = a.data() + s;
      if (inverse) {
        for (int i = 0; i < h; i++) x[i + h] ^= x[i], x[i] ^= MulF2_64(c, x[i + h]);
      } else {
        for (int i = 0; i < h; i++) x[i] ^= MulF2_64(c, x[i + h]), x[i + h] ^= x[i];
      }
    }
  }
  if (inverse) NovelBasis(a, k, 1, true);
}

// The product of two non-empty polynomials over F_{2^64}, in O(n log n) products and
// O(n log n log log n) xors for n = |a| + |b|.
F2_64_TARGET inline std::vector<uint64_t> ConvolutionF2_64(std::vector<uint64_t> a,
                                                           std::vector<uint64_t> b) {
  const int n = a.size() + b.size() - 1, len = std::bit_ceil(unsigned(n));
  a.resize(len), b.resize(len);
  AdditiveFft(a, false), AdditiveFft(b, false);
  for (int i = 0; i < len; i++) a[i] = MulF2_64(a[i], b[i]);
  AdditiveFft(a, true);
  a.resize(n);
  return a;
}
