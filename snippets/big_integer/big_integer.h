#pragma once

#include <algorithm>
#include <bit>
#include <compare>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// A signed integer in limbs of 9 decimal digits (RADIX = 10) or 8 hexadecimal ones (RADIX = 16),
// so that text in RADIX is read and written in linear time. For n limbs: + and - in O(n); * by
// schoolbook, else by NTT over three primes in O(n log n), for products up to 2^23 limbs; DivMod
// by Knuth's algorithm D, else by long division with Newton's reciprocal in O(n log n). The
// thresholds, on the shorter factor and on the shorter of the divisor and the quotient, are where
// the faster method changes, as measured.
template <int RADIX = 10>
class BigInteger {
public:
  using Limbs = std::vector<uint32_t>;
  static constexpr uint64_t BASE = RADIX == 10 ? 1000000000 : uint64_t(1) << 32;
  static constexpr int DIGITS = RADIX == 10 ? 9 : 8;  // per limb
  static constexpr int MUL_THRESHOLD = RADIX == 10 ? 256 : 128, DIV_THRESHOLD = 384;  // limbs

  bool negative = false;
  Limbs d;  // least significant first, no leading zeros: 0 is empty and not negative

  BigInteger() = default;
  BigInteger(int64_t x) : negative(x < 0) {
    for (uint64_t y = negative ? -uint64_t(x) : x; y > 0; y /= BASE) d.push_back(y % BASE);
  }
  // Digits in RADIX, of either case, after an optional '-'.
  explicit BigInteger(std::string_view s) : negative(!s.empty() && s[0] == '-') {
    s.remove_prefix(negative);
    d.resize((s.size() + DIGITS - 1) / DIGITS);
    for (size_t i = 0; i < d.size(); i++) {
      const size_t r = s.size() - DIGITS * i, l = r > DIGITS ? r - DIGITS : 0;
      for (size_t j = l; j < r; j++) {
        d[i] = d[i] * RADIX + (s[j] <= '9' ? s[j] - '0' : (s[j] | 32) - 'a' + 10);
      }
    }
    Trim();
  }

  // Upper case digits.
  std::string ToString() const {
    if (d.empty()) return "0";
    int top = 0;  // digits in the top limb
    for (uint32_t x = d.back(); x > 0; x /= RADIX) top++;
    std::string s(negative + top + DIGITS * (d.size() - 1), '-');
    char* p = s.data() + s.size();
    for (size_t i = 0; i < d.size(); i++) {
      uint32_t x = d[i];
      for (int j = i + 1 < d.size() ? DIGITS : top; j > 0; j--, x /= RADIX) {
        *--p = "0123456789ABCDEF"[x % RADIX];
      }
    }
    return s;
  }

  friend bool operator==(const BigInteger& a, const BigInteger& b) = default;
  friend std::strong_ordering operator<=>(const BigInteger& a, const BigInteger& b) {
    if (a.negative != b.negative) return b.negative <=> a.negative;
    return a.negative ? Compare(b.d, a.d) : Compare(a.d, b.d);
  }

  BigInteger operator-() const {
    BigInteger x = *this;
    x.negative = !negative && !d.empty();
    return x;
  }
  BigInteger& operator+=(const BigInteger& b) { return Add(b.d, b.negative); }
  BigInteger& operator-=(const BigInteger& b) { return Add(b.d, !b.negative); }
  BigInteger& operator*=(const BigInteger& b) { return *this = *this * b; }
  friend BigInteger operator+(BigInteger a, const BigInteger& b) { return std::move(a += b); }
  friend BigInteger operator-(BigInteger a, const BigInteger& b) { return std::move(a -= b); }
  friend BigInteger operator*(const BigInteger& a, const BigInteger& b) {
    BigInteger c;
    c.d = Mul(a.d, b.d);
    c.negative = a.negative != b.negative;
    c.Trim();
    return c;
  }
  friend BigInteger operator/(const BigInteger& a, const BigInteger& b) {
    return DivMod(a, b).first;
  }
  friend BigInteger operator%(const BigInteger& a, const BigInteger& b) {
    return DivMod(a, b).second;
  }

  // {q, r} with a = q b + r, q rounded toward zero as in C++ (r has the sign of a), for b != 0.
  friend std::pair<BigInteger, BigInteger> DivMod(const BigInteger& a, const BigInteger& b) {
    const int m = a.d.size(), n = b.d.size(), k = m - n + 1;  // k: limbs of q, at most
    BigInteger q, r = a;
    r.negative = false;
    if (std::min(k, n) <= DIV_THRESHOLD) {
      q.d = DivModKnuth(r.d, b.d);
    } else {
      // Long division in chunks of c limbs of q, each from r < b BASE^c: the top limbs of r times
      // x = 1 / b, off by a few at most, then corrected. Two chunks at least, as x then needs half
      // the precision, and c <= bit_ceil(n) - 2 (< 2n), for which both products fit NTTs of
      // length 2 bit_ceil(n).
      BigInteger b_abs = b;
      b_abs.negative = false;
      const int c = std::min((k + 1) / 2, int(std::bit_ceil(unsigned(n))) - 2);
      const BigInteger x = Inv(b_abs, c + 2);
      q.d.resize(k + c);
      int p = (m - n) / c * c;
      r = Shift(r, -p);
      for (; p >= 0; p -= c) {
        BigInteger qc = Shift(Shift(r, 2 - n) * x, -c - 4);
        r -= qc * b_abs;
        for (; r.negative; r += b_abs) qc -= 1;
        for (; r >= b_abs; r -= b_abs) qc += 1;
        std::copy(qc.d.begin(), qc.d.end(), q.d.begin() + p);
        if (p > 0) {  // r BASE^c + the next c limbs of a
          r.d.insert(r.d.begin(), a.d.begin() + p - c, a.d.begin() + p);
          r.Trim();
        }
      }
    }
    q.negative = a.negative != b.negative, r.negative = a.negative;
    q.Trim(), r.Trim();
    return {std::move(q), std::move(r)};
  }

private:
  void Trim() {
    while (!d.empty() && d.back() == 0) d.pop_back();
    negative = negative && !d.empty();
  }

  static std::strong_ordering Compare(const Limbs& a, const Limbs& b) {
    if (a.size() != b.size()) return a.size() <=> b.size();
    return std::lexicographical_compare_three_way(a.rbegin(), a.rend(), b.rbegin(), b.rend());
  }

  BigInteger& Add(const Limbs& b, bool b_negative) {
    if (negative == b_negative) {
      if (d.size() < b.size()) d.resize(b.size());
      uint64_t carry = 0;
      for (size_t i = 0; i < d.size() && (carry > 0 || i < b.size()); i++) {
        carry += d[i] + uint64_t(i < b.size() ? b[i] : 0);
        d[i] = carry % BASE;
        carry /= BASE;
      }
      if (carry > 0) d.push_back(carry);
    } else if (Compare(d, b) >= 0) {
      Sub(d, b);
    } else {
      Limbs c = b;
      Sub(c, d);
      d = std::move(c);
      negative = b_negative;
    }
    Trim();
    return *this;
  }

  // a -= b for a >= b, leaving leading zeros.
  static void Sub(Limbs& a, const Limbs& b) {
    bool borrow = false;
    for (size_t i = 0; i < a.size() && (borrow || i < b.size()); i++) {
      const int64_t x = int64_t(a[i]) - borrow - (i < b.size() ? b[i] : 0);
      borrow = x < 0;
      a[i] = borrow ? x + BASE : x;
    }
  }

  // The product, with leading zeros.
  static Limbs Mul(const Limbs& a, const Limbs& b) {
    if (a.size() > b.size()) return Mul(b, a);
    const size_t n = a.size(), m = b.size();
    if (n == 0) return {};
    if (n > MUL_THRESHOLD) return MulNtt(a, b);
    if (n == 1) {
      Limbs c(m + 1);
      std::copy(b.begin(), b.end(), c.begin());
      MulSmall(c, a[0]);
      return c;
    }
    // Rows of products summed in 64 bits and carried every K rows, which keeps the carries off
    // the chain of dependent operations: K products below BASE^2 and two carries fit.
    constexpr size_t K = RADIX == 10 ? 16 : 1;
    std::vector<uint64_t> c(n + m);
    for (size_t i = 0; i < n; i++) {
      for (size_t j = 0; j < m; j++) c[i + j] += uint64_t(a[i]) * b[j];
      if (i % K == K - 1 || i == n - 1) {
        uint64_t carry = 0;
        for (size_t j = i - i % K; j <= i + m; j++) {
          carry += c[j];
          c[j] = carry % BASE;
          carry /= BASE;
        }
      }
    }
    return Limbs(c.begin(), c.end());
  }

  // The exact coefficients, below min(n, m) BASE^2 < 2^87, from three primes by Garner's
  // algorithm, carried as they come.
  static Limbs MulNtt(const Limbs& a, const Limbs& b) {
    constexpr uint32_t P0 = 998244353, P1 = 897581057, P2 = 880803841;
    using mint1 = atcoder::static_modint<P1>;
    using mint2 = atcoder::static_modint<P2>;
    const auto c0 = atcoder::convolution<P0>(a, b), c1 = atcoder::convolution<P1>(a, b),
               c2 = atcoder::convolution<P2>(a, b);
    const mint1 inv0 = mint1(P0).inv();
    const mint2 inv01 = (mint2(P0) * P1).inv();
    // x0 + x1 P0 + x2 P0 P1, with P0 P1 = WQ BASE + WR so as to stay within 64 bits.
    constexpr uint64_t WQ = uint64_t(P0) * P1 / BASE, WR = uint64_t(P0) * P1 % BASE;
    Limbs c(a.size() + b.size());
    uint64_t carry = 0;
    for (size_t i = 0; i < c0.size(); i++) {
      const uint64_t x1 = ((c1[i] - mint1(c0[i])) * inv0).val();
      const uint64_t x2 = ((c2[i] - mint2(c0[i]) - mint2(x1) * P0) * inv01).val();
      carry += c0[i] + x1 * P0 + x2 * WR;
      c[i] = carry % BASE;
      carry = carry / BASE + x2 * WQ;
    }
    c.back() = carry;
    return c;
  }

  // Replaces a by a mod b and returns a / b, with leading zeros, for b > 0: Knuth's algorithm D
  // in O((m - n + 1) n).
  static Limbs DivModKnuth(Limbs& a, const Limbs& b) {
    const int m = a.size(), n = b.size();
    if (m < n) return {};
    if (n == 1) {
      Limbs q = std::move(a);
      const uint32_t r = DivSmall(q, b[0]);
      a.assign(r != 0, r);  // {r}, or empty for 0
      return q;
    }
    // Scaled so that the top limb of v is at least BASE / 2: an estimate qh of a limb of the
    // quotient from the top two limbs is then at most 2 too large, and 1 after the test on the
    // third.
    const uint64_t f = BASE / (b.back() + uint64_t(1));
    Limbs v = b;
    MulSmall(v, f);
    a.push_back(MulSmall(a, f));
    Limbs q(m - n + 1);
    for (int j = m - n; j >= 0; j--) {
      const uint64_t top = a[j + n] * BASE + a[j + n - 1];
      uint64_t qh = top / v[n - 1], rh = top % v[n - 1];
      while (qh >= BASE || qh * v[n - 2] > rh * BASE + a[j + n - 2]) {
        qh--;
        rh += v[n - 1];
        if (rh >= BASE) break;
      }
      // a[j, j + n] -= qh v, the high halves of the products carried apart from the borrows,
      // then v added back if that went below 0, which is rare.
      uint64_t high = 0;
      int64_t borrow = 0;  // 0, 1 or 2
      for (int i = 0; i <= n; i++) {
        const uint64_t p = i < n ? qh * v[i] : 0;
        const int64_t x = int64_t(a[i + j]) - int64_t(p % BASE + high) - borrow;
        high = p / BASE;
        borrow = (x < 0) + (x < -int64_t(BASE));
        a[i + j] = x + borrow * int64_t(BASE);
      }
      if (borrow > 0) {
        qh--;
        uint64_t carry = 0;
        for (int i = 0; i <= n; i++) {
          carry += a[i + j] + uint64_t(i < n ? v[i] : 0);
          a[i + j] = carry % BASE;
          carry /= BASE;
        }
      }
      q[j] = qh;
    }
    a.resize(n);
    DivSmall(a, f);
    while (!a.empty() && a.back() == 0) a.pop_back();
    return q;
  }

  // a *= f in place, returning the carry out of the top limb.
  static uint32_t MulSmall(Limbs& a, uint64_t f) {
    uint64_t carry = 0;
    for (uint32_t& x : a) {
      carry += x * f;
      x = carry % BASE;
      carry /= BASE;
    }
    return carry;
  }

  // a /= f in place, returning the remainder.
  static uint32_t DivSmall(Limbs& a, uint64_t f) {
    uint64_t r = 0;
    for (size_t i = a.size(); i-- > 0;) {
      r = r * BASE + a[i];
      a[i] = r / f;
      r %= f;
    }
    return r;
  }

  // x BASE^k, or x / BASE^-k rounded toward zero for k < 0.
  static BigInteger Shift(BigInteger x, int k) {
    if (k < 0) {
      x.d.erase(x.d.begin(), x.d.begin() + std::min<size_t>(-k, x.d.size()));
    } else if (!x.d.empty()) {
      x.d.insert(x.d.begin(), k, 0);
    }
    x.Trim();
    return x;
  }

  // BASE^(n + l) / b within a few, for b > 0 of n limbs, from its top l + 2 limbs: Newton's step
  // y + y (1 - b y) from y = BASE^(n + h) / b, h = l / 2 + 1, doubles the precision.
  static BigInteger Inv(const BigInteger& b, int l) {
    const int n = b.d.size(), nt = std::min(n, l + 2);
    const BigInteger bt = Shift(b, nt - n);
    if (l <= DIV_THRESHOLD) {
      BigInteger x = Shift(1, nt + l), q;
      q.d = DivModKnuth(x.d, bt.d);
      q.Trim();
      return q;
    }
    const int h = l / 2 + 1, t = std::max(0, nt + h - l - 1);
    const BigInteger y = Inv(bt, h), e = Shift(1, nt + h) - bt * y;  // |e| < a few BASE^nt
    // y e / BASE^(nt + 2h - l), without the t low limbs of e, worth less than 1.
    return Shift(y, l - h) + Shift(y * Shift(e, -t), t - (nt + 2 * h - l));
  }
};
