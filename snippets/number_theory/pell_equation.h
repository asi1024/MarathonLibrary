#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>


// The solutions x, y > 0 of x^2 - d y^2 = n for d not a square (none if it is one): Next()
// returns them one at a time by increasing x and y, and std::nullopt once the rest do not fit in
// 64 bits. For n != -1 there is none at all if x1 + y1 sqrt(d), the least solution for n = 1, or
// a solution met on the way does not fit in 64 bits.
//
// Example: the solutions of x^2 - 2 y^2 = 1 below 1e18: (3, 2), (17, 12), (99, 70), ...
//
//   PellEquation pell(2);
//   while (const auto s = pell.Next()) {
//     const auto [x, y] = *s;
//     if (x >= 1e18) break;
//   }
//
// Every solution is +-(x + y sqrt(d)) (x1 + y1 sqrt(d))^i for an integer i and one of finitely
// many classes (x, y). In a class, x and y are both positive exactly where
// x + y sqrt(d) > sqrt(|n|), and |y| is the least where it is nearest sqrt(|n|), so the least
// y >= 0, or the next one, is the least solution b_j with x, y > 0. These lie in
// (sqrt(|n|), sqrt(|n|) (x1 + y1 sqrt(d))]: sorted, the solutions are b_1, ..., b_c, then each
// times x1 + y1 sqrt(d), and so on, and Next() takes the classes in turn.
class PellEquation {
public:
  PellEquation(uint64_t d, int64_t n = 1) : d(d) {
    std::tie(x1, y1) = Least(d, 1);
    if (n == -1) {  // also where x1 does not fit
      const auto [t, u] = Least(d, -1);
      if (t != 0) next.push_back({t, u});
    } else if (!Classes(n)) {
      next.clear();
    }
    std::ranges::sort(next);
  }

  // The next solution, or std::nullopt if the rest do not fit in 64 bits.
  std::optional<std::pair<uint64_t, uint64_t>> Next() {
    if (next.empty() || next[at].first >> 64 || next[at].second >> 64) return std::nullopt;
    const auto [x, y] = next[at];
    const auto after = x1 == 0 ? std::nullopt : Times(1, x, y, x1, y1);
    next[at] = after.value_or(Pair{-1, 0});  // -1 does not fit
    at = (at + 1) % next.size();
    return std::pair<uint64_t, uint64_t>(x, y);
  }

private:
  using i128 = __int128;
  using Pair = std::pair<i128, i128>;

  uint64_t d, x1 = 0, y1 = 0;
  std::vector<Pair> next;  // the next solution of each class, by increasing x
  size_t at = 0;           // the class of the next solution

  // The least solution x, y > 0 of x^2 - d y^2 = sign (1 or -1), or {0, 0} if there is none (d a
  // square, or sign = -1 and the period below even) or x does not fit in 64 bits, from the
  // continued fraction [a0; a1, a2, ...] of sqrt(d): its convergents p/q satisfy
  // p_{k-1}^2 - d q_{k-1}^2 = (-1)^k s_k, s_k being the denominator of the k-th complete quotient,
  // and s_k = 1 exactly where a period ends. As p grows at least like the Fibonacci numbers, it
  // takes at most 93 steps.
  static std::pair<uint64_t, uint64_t> Least(uint64_t d, int sign) {
    uint64_t a0 = std::sqrt(double(d));
    while ((unsigned __int128)a0 * a0 > d) a0--;
    while ((unsigned __int128)(a0 + 1) * (a0 + 1) <= d) a0++;
    if (a0 * a0 == d) return {0, 0};
    // The k-th complete quotient is (sqrt(d) + m) / s, with a = its floor; p1/q1 the (k-1)-th
    // convergent and p0/q0 the one before.
    uint64_t m = 0, s = 1, a = a0, p0 = 1, p1 = a0, q0 = 0, q1 = 1;
    for (int k = 1;; k++) {
      m = s * a - m, s = (d - m * m) / s, a = (a0 + m) / s;
      if (s == 1 && (k % 2 == 0) == (sign == 1)) return {p1, q1};
      if (s == 1 && sign == -1) return {0, 0};  // the period is even
      const unsigned __int128 p = (unsigned __int128)a * p1 + p0;
      if (p >> 64) return {0, 0};
      p0 = p1, p1 = p;
      const uint64_t q = a * q1 + q0;
      q0 = q1, q1 = q;
    }
  }

  // +-f (x + y sqrt(d)) (c + e sqrt(d)) with y >= 0, or nothing if a product leaves i128.
  std::optional<Pair> Times(i128 f, i128 x, i128 y, i128 c, i128 e) const {
    i128 xc, ye, yed, xe, yc, rx, ry;
    if (__builtin_mul_overflow(x, c, &xc) || __builtin_mul_overflow(y, e, &ye) ||
        __builtin_mul_overflow(ye, i128(d), &yed) || __builtin_add_overflow(xc, yed, &rx) ||
        __builtin_mul_overflow(x, e, &xe) || __builtin_mul_overflow(y, c, &yc) ||
        __builtin_add_overflow(xe, yc, &ry) || __builtin_mul_overflow(rx, f, &rx) ||
        __builtin_mul_overflow(ry, f, &ry)) {
      return std::nullopt;
    }
    if (ry < 0 || (ry == 0 && rx < 0)) rx = -rx, ry = -ry;
    return Pair{rx, ry};
  }

  // The least solution with x, y > 0 of each class, for n != 0; false if (x1, y1), or a solution
  // met on the way, does not fit in 64 bits. By the LMM algorithm, in O(|n|) plus O(period^2) per
  // class: for each f with f^2 | n and each z in (-|m| / 2, |m| / 2] with z^2 = d mod |m|,
  // m = n / f^2, the continued fraction of (z + sqrt(d)) / |m| is followed to the first complete
  // quotient (P + sqrt(d)) / Q with Q = +-1, if any before it repeats. The convergent r/s before
  // it has r^2 - d s^2 = +-m: the class is that of f (r + s sqrt(d)), or, for -m, of
  // f (r + s sqrt(d)) (t +- u sqrt(d)) with t^2 - d u^2 = -1, none if there is no such (t, u).
  // m = 1 is the class of (f, 0). A solution is then moved by powers of x1 + y1 sqrt(d) while
  // that makes y smaller.
  bool Classes(int64_t n) {
    if (x1 == 0) return false;
    const auto [t, u] = Least(d, -1);
    i128 a0 = std::sqrt(double(d));
    while (a0 * a0 > d) a0--;
    while ((a0 + 1) * (a0 + 1) <= d) a0++;
    const i128 an = n < 0 ? -i128(n) : n, limit = i128(1) << 63;
    auto floor_div = [](i128 a, i128 b) { return a >= 0 ? a / b : -((-a + b - 1) / b); };
    for (i128 f = 1; f * f <= an; f++) {
      if (an % (f * f) != 0) continue;
      const i128 am = an / (f * f), m = n < 0 ? -am : am;
      if (m == 1) {
        next.push_back({f, 0});
        continue;
      }
      for (i128 z = -((am - 1) / 2); z <= am / 2; z++) {
        if ((z * z - d) % am != 0) continue;
        // The complete quotient (p + sqrt(d)) / q; s1, r1 = B_{i-1}, G_{i-1} and s0, r0 the ones
        // before, kept while they stay below 2^63.
        i128 p = z, q = am, s0 = 1, s1 = 0, r0 = -z, r1 = am;
        bool small = true;
        std::vector<Pair> seen;
        for (int i = 0;; i++) {
          seen.push_back({p, q});
          const i128 a = q > 0 ? floor_div(p + a0, q) : -floor_div(p + a0, -q) - 1;
          if (small) {
            const i128 s = a * s1 + s0, r = a * r1 + r0;
            s0 = s1, s1 = s, r0 = r1, r1 = r;
            small = s < limit && r < limit && r > -limit;
          }
          p = a * q - p, q = (d - p * p) / q;
          if (q == 1 || q == -1) {
            if (!small) return false;
            // r1^2 - d s1^2 = (-1)^(i + 1) q am.
            auto sol = Times(f, r1, s1, 1, 0);
            if ((i % 2 == 0 ? -q : q) * am != m) {
              if (t == 0) break;
              sol = Times(f, r1, s1, t, -i128(u));
              if (!sol) sol = Times(f, r1, s1, t, u);
            }
            if (!sol) return false;
            auto [x, y] = *sol;
            for (bool moved = true; moved;) {
              moved = false;
              for (const i128 e : {-i128(y1), i128(y1)}) {
                const auto other = Times(1, x, y, x1, e);
                if (other && (other->second < y || (other->second == y && other->first > x))) {
                  std::tie(x, y) = *other, moved = true;
                }
              }
            }
            if (x >= limit || x <= -limit || y >= limit) return false;
            next.push_back({x, y});
            break;
          }
          if (std::ranges::find(seen, Pair{p, q}) != seen.end()) break;
        }
      }
    }
    for (auto& [x, y] : next) {
      if (x > 0 && y > 0) continue;
      const auto up = Times(1, x, y, x1, y1);  // with the sign that makes x, y > 0
      if (!up) return false;
      std::tie(x, y) = *up;
    }
    return true;
  }
};
