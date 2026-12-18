#pragma once

#include <algorithm>
#include <array>
#include <climits>
#include <numeric>
#include <utility>
#include <vector>


// The Stern-Brocot tree of the positive rationals, walked in runs of steps the same way, so that
// each function below is O(log max(p, q)) by Euclid's algorithm. No value exceeds the inputs.

// A node p/q = (lp + rp) / (lq + rq) at depth depth, the root 1/1 at depth 0. Its descendants
// are the rationals strictly between its bounds lp/lq and rp/rq, 0/1 and 1/0 at the root.
struct SternBrocotNode {
  long long lp = 0, lq = 1, rp = 1, rq = 0, depth = 0;

  long long P() const { return lp + rp; }
  long long Q() const { return lq + rq; }
  // k steps to the left ('L') or right ('R') child.
  void Move(char c, long long k) {
    if (c == 'L') {
      rp += k * lp, rq += k * lq;
    } else {
      lp += k * rp, lq += k * rq;
    }
    depth += k;
  }
};

// The path from 1/1 down to p/q (reduced or not) as runs {'L' or 'R', length}.
inline std::vector<std::pair<char, long long>> SternBrocotPath(long long p, long long q) {
  std::vector<std::pair<char, long long>> path;
  while (p != q) {
    if (p > q) {
      const long long k = (p - 1) / q;
      path.push_back({'R', k}), p -= k * q;
    } else {
      const long long k = (q - 1) / p;
      path.push_back({'L', k}), q -= k * p;
    }
  }
  return path;
}

// The node p/q, or its ancestor at depth d if it is deeper.
inline SternBrocotNode SternBrocotDescend(long long p, long long q, long long d = LLONG_MAX) {
  SternBrocotNode node;
  for (const auto& [c, k] : SternBrocotPath(p, q)) {
    if (node.depth == d) break;
    node.Move(c, std::min(k, d - node.depth));
  }
  return node;
}

// The lowest common ancestor of p/q and r/s: the end of the common prefix of their paths.
inline SternBrocotNode SternBrocotLca(long long p, long long q, long long r, long long s) {
  const auto a = SternBrocotPath(p, q), b = SternBrocotPath(r, s);
  SternBrocotNode node;
  for (size_t i = 0; i < a.size() && i < b.size() && a[i].first == b[i].first; i++) {
    node.Move(a[i].first, std::min(a[i].second, b[i].second));
    if (a[i].second != b[i].second) break;
  }
  return node;
}

// {a, b, c, d}: the largest a/b <= x/y and the smallest c/d >= x/y among the fractions of
// numerator and denominator at most n, 0/1 or 1/0 if there is none. Walks toward x/y as long as
// the moving bound stays within n; then no fraction within n lies strictly between the bounds.
inline std::array<long long, 4> BestRationalApproximation(long long n, long long x, long long y) {
  const long long g = std::gcd(x, y);
  x /= g, y /= g;
  if (x <= n && y <= n) return {x, y, x, y};
  SternBrocotNode node;
  for (const auto& [c, k] : SternBrocotPath(x, y)) {
    // Each step adds dp/dq to the bound p/q.
    const auto [p, q, dp, dq] = c == 'L' ? std::array{node.rp, node.rq, node.lp, node.lq}
                                         : std::array{node.lp, node.lq, node.rp, node.rq};
    const long long t = std::min({k, dp > 0 ? (n - p) / dp : k, dq > 0 ? (n - q) / dq : k});
    node.Move(c, t);
    if (t < k) break;
  }
  return {node.lp, node.lq, node.rp, node.rq};
}
