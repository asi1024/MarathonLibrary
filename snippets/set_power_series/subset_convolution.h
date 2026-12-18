#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>


// The ranked zeta transform of a set power series f of size 2^n, over a static_modint with an odd
// MOD < 2^30: for each subset S and rank r <= n, the sum of f[T] over the subsets T of S with
// |T| = r, which is 0 for r > |S|. Subset convolution, exp and log are pointwise in it, on the
// polynomials in r mod x^(n + 1), one for each S. In O(2^n n^2) time and 4 (n + 1) 2^n bytes.
//
// The subsets i B + t, t < B = 4, make up block i, stored rank-major at g[(i (n + 1) + r) B + t]
// so that a loop over the ranks and subsets of a block vectorises; n is at least LOG_B, f padded
// with zeros. The transform over the bits of t is done when f is put in, and its inverse when the
// result is taken out. Over the bits of i, the transform goes two bits at a time, depth-first for
// the cache, on the ranks r <= popcount(i) + LOG_B only; the inverse on those from popcount(i).
template <class mint>
class RankedZeta {
public:
  static constexpr int LOG_B = 2, B = 1 << LOG_B;
  static constexpr uint32_t MOD = mint::mod();
  static_assert(MOD < (1u << 30));
  int n, size;
  std::vector<uint32_t> g;

  explicit RankedZeta(const std::vector<mint>& f)
      : n(std::max(std::countr_zero(f.size()), LOG_B)), size(f.size()), g(size_t(n + 1) << n) {
    for (int i = 0; i < Blocks(); i++) {
      uint32_t* x = Block(i) + std::popcount(unsigned(i)) * B;
      for (int t = 0; t < B && i * B + t < size; t++) {
        const uint32_t v = f[i * B + t].val();
        uint32_t* row = x + std::popcount(unsigned(t)) * B;
        for (int s = 0; s < B; s++) row[s] += (s & t) == t ? v : 0;
      }
      for (int j = 0; j < (LOG_B + 1) * B; j++) x[j] = std::min(x[j], x[j] - MOD);  // 2 terms
    }
    Zeta(0, Blocks());
  }

  int Blocks() const { return 1 << (n - LOG_B); }
  uint32_t* Block(int i) { return g.data() + size_t(i) * (n + 1) * B; }

  // The transform over the bits of i in [lo, lo + len): x1 += x0, x2 += x0, x3 += x0 + x1 + x2
  // for the blocks x0, x1, x2, x3 at lo + j, lo + j + len / 4, ..., then each quarter. A sum of 4
  // residues fits in 32 bits, and min(y, y - MOD) is y mod MOD with no branch, so the loops
  // vectorise.
  void Zeta(int lo, int len) {
    if (len == 2) {
      const int m = (std::popcount(unsigned(lo)) + LOG_B + 1) * B;
      const uint32_t* x0 = Block(lo);
      uint32_t* x1 = Block(lo + 1);
#pragma GCC ivdep
      for (int j = 0; j < m; j++) x1[j] = std::min(x0[j] + x1[j], x0[j] + x1[j] - MOD);
    }
    if (len < 4) return;
    const int q = len / 4;
    for (int i = lo; i < lo + q; i++) {
      const int m = (std::popcount(unsigned(i)) + LOG_B + 2) * B;
      uint32_t *x0 = Block(i), *x1 = Block(i + q), *x2 = Block(i + 2 * q), *x3 = Block(i + 3 * q);
#pragma GCC ivdep
      for (int j = 0; j < m; j++) {
        const uint32_t a = x0[j] + x1[j], b = x0[j] + x2[j], c = a + x2[j] + x3[j];
        const uint32_t d = std::min(c, c - 2 * MOD);
        x1[j] = std::min(a, a - MOD);
        x2[j] = std::min(b, b - MOD);
        x3[j] = std::min(d, d - MOD);
      }
    }
    for (int k = 0; k < 4; k++) Zeta(lo + k * q, q);
  }

  // The inverse of Zeta(lo, len), on the ranks from the popcount of each block written.
  void Mobius(int lo, int len) {
    if (len == 2) {
      const int p = std::popcount(unsigned(lo + 1)), m = (n + 1 - p) * B;
      const uint32_t* x0 = Block(lo) + p * B;
      uint32_t* x1 = Block(lo + 1) + p * B;
#pragma GCC ivdep
      for (int j = 0; j < m; j++) x1[j] = std::min(x1[j] - x0[j], x1[j] - x0[j] + MOD);
    }
    if (len < 4) return;
    const int q = len / 4;
    for (int k = 0; k < 4; k++) Mobius(lo + k * q, q);
    for (int i = lo; i < lo + q; i++) {
      const int p = std::popcount(unsigned(i)) + 1, m = (n + 1 - p) * B;
      uint32_t *x0 = Block(i) + p * B, *x1 = Block(i + q) + p * B;
      uint32_t *x2 = Block(i + 2 * q) + p * B, *x3 = Block(i + 3 * q) + p * B;
#pragma GCC ivdep
      for (int j = 0; j < m; j++) {
        const uint32_t a = x1[j] - x0[j], b = x2[j] - x0[j];
        const uint32_t c = x3[j] + x0[j] + 2 * MOD - x1[j] - x2[j];
        const uint32_t d = std::min(c, c - 2 * MOD);
        x1[j] = std::min(a, a + MOD);
        x2[j] = std::min(b, b + MOD);
        x3[j] = std::min(d, d - MOD);
      }
    }
  }

  // The set power series h of which this is the transform: h[S] is rank |S| of the inverse at S.
  // Destroys the transform.
  std::vector<mint> Mobius() {
    Mobius(0, Blocks());
    std::vector<mint> h(size);
    for (int i = 0; i < Blocks(); i++) {
      uint32_t x[(LOG_B + 1) * B];  // ranks popcount(i) + 0, 1, 2
      std::copy_n(Block(i) + std::popcount(unsigned(i)) * B, (LOG_B + 1) * B, x);
      for (int w = 1; w < B; w *= 2) {
        for (int j = 0; j < (LOG_B + 1) * B; j++) {
          if (j & w) x[j] = std::min(x[j] - x[j - w], x[j] - x[j - w] + MOD);
        }
      }
      for (int t = 0; t < B && i * B + t < size; t++) {
        h[i * B + t] = mint::raw(x[std::popcount(unsigned(t)) * B + t]);
      }
    }
    return h;
  }

  // x 2^-32 mod MOD for x < 4 MOD 2^32, by Montgomery's reduction, which vectorises where % does
  // not: (x >> 32) + (lo + m MOD) / 2^32 for lo = x mod 2^32 and m = -lo / MOD mod 2^32.
  static uint32_t Reduce(uint64_t x) {
    static constexpr uint32_t NEG_INV = [] {
      uint32_t v = MOD;  // 1 / MOD mod 2^32 by Newton's iteration: 3, 6, ..., 48 bits right
      for (int i = 0; i < 4; i++) v *= 2 - MOD * v;
      return -v;
    }();
    const uint32_t lo = x, a = x >> 32, b = std::min(a, a - 2 * MOD), c = std::min(b, b - MOD);
    const uint32_t y = c + ((uint64_t(lo * NEG_INV) * MOD + lo) >> 32);
    return std::min(y, y - MOD);
  }

  // out[t] = 2^-32 times the sum of x[r B + t] y[(k - r) B + t] over lo <= r <= hi, mod MOD, for
  // the B subsets t of a block, from at most 32 terms. Four products at a time keep the sums in
  // registers; up to 16 of them are below 4 MOD 2^32.
  static void Dot(uint32_t* out, const uint32_t* x, const uint32_t* y, int lo, int hi, int k) {
    uint64_t acc[B] = {};
    int r = lo;
    for (; r + 3 <= hi; r += 4) {
      for (int t = 0; t < B; t++) {
        const uint32_t *a = x + r * B + t, *b = y + (k - r) * B + t;
        acc[t] += uint64_t(a[0]) * b[0] + uint64_t(a[B]) * b[-B] + uint64_t(a[2 * B]) * b[-2 * B] +
                  uint64_t(a[3 * B]) * b[-3 * B];
      }
      if (r - lo == 12) {
        for (int t = 0; t < B; t++) acc[t] %= MOD;
      }
    }
    for (; r <= hi; r++) {
      for (int t = 0; t < B; t++) acc[t] += uint64_t(x[r * B + t]) * y[(k - r) * B + t];
    }
    for (int t = 0; t < B; t++) out[t] = Reduce(acc[t]);
  }
};

// h[S] = the sum of a[T] b[S - T] over the subsets T of S, for a and b of size 2^n over a
// static_modint with an odd MOD < 2^30, in O(2^n n^2): 55 ms for n = 20. At each S, the polynomials
// of the ranked zeta transforms are multiplied mod x^(n + 1), on the ranks k >= |S| that the
// inverse reads, from a[r] b[k - r] with r, k - r <= |S|.
template <class mint>
std::vector<mint> SubsetConvolution(const std::vector<mint>& a, const std::vector<mint>& b) {
  using Z = RankedZeta<mint>;
  constexpr int B = Z::B;
  Z x(a), y(b);
  const mint r32 = mint(1ull << 32);
  const uint32_t r64 = (r32 * r32).val();
  for (int i = 0; i < x.Blocks(); i++) {
    const int p = std::popcount(unsigned(i)), top = p + Z::LOG_B;
    uint32_t *u = x.Block(i), *v = y.Block(i);
    for (int j = 0; j < (top + 1) * B; j++) v[j] = Z::Reduce(uint64_t(v[j]) * r64);  // v 2^32
    for (int k = x.n; k >= p; k--) {
      Z::Dot(u + k * B, u, v, std::max(0, k - top), std::min(k, top), k);
    }
  }
  return x.Mobius();
}
