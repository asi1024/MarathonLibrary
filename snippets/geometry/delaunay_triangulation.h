#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>


// The edges {i, j} of a Delaunay triangulation of the points p, by Guibas and Stolfi's divide and
// conquer on quad-edges in O(n log n): no point lies strictly inside the circumcircle of a
// triangle, and collinear points give a path. Of coincident points one is triangulated and the
// others are joined to it alone, so the edges connect all n points and contain a Euclidean minimum
// spanning tree. Exact for |x|, |y| <= 9e8: an in-circle determinant is at most 192 * 9e8^4 <
// 2^127 (and < 2^63 for |x|, |y| <= 1.4e4).
inline std::vector<std::pair<int, int>> DelaunayTriangulation(
    const std::vector<std::pair<long long, long long>>& p) {
  const int n = p.size();
  std::vector<int> order(n), id;  // id: the distinct points in (x, y) order
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(), [&](int i, int j) { return p[i] < p[j]; });
  std::vector<std::pair<int, int>> edges;
  std::vector<long long> x, y;
  for (int k = 0; k < n; k++) {
    if (k > 0 && p[order[k]] == p[order[k - 1]]) {
      edges.push_back({id.back(), order[k]});
    } else {
      id.push_back(order[k]);
      x.push_back(p[order[k]].first), y.push_back(p[order[k]].second);
    }
  }
  // > 0 iff a, b, c turn left.
  auto turn = [&](int a, int b, int c) {
    return (x[b] - x[a]) * (y[c] - y[a]) - (y[b] - y[a]) * (x[c] - x[a]);
  };
  // Whether d lies strictly inside the circle through a, b, c in counterclockwise order.
  auto in_circle = [&](int a, int b, int c, int d) {
    const long long ax = x[a] - x[d], ay = y[a] - y[d], bx = x[b] - x[d], by = y[b] - y[d];
    const long long cx = x[c] - x[d], cy = y[c] - y[d];
    return __int128(ax * ax + ay * ay) * (bx * cy - by * cx) +
               __int128(bx * bx + by * by) * (cx * ay - cy * ax) +
               __int128(cx * cx + cy * cy) * (ax * by - ay * bx) > 0;
  };
  // Quad-edge e = 4g + r is edge g turned r quarters, the dual for odd r; e ^ 2 is its reverse and
  // next[e] the next one counterclockwise around its origin. A primal e starts at from[e / 2],
  // which is -1 once deleted; deleted edges are reused.
  std::vector<int> next, from, reuse;
  auto rot = [](int e) { return (e & ~3) | ((e + 1) & 3); };
  auto org = [&](int e) { return from[e >> 1]; };
  auto dest = [&](int e) { return from[(e ^ 2) >> 1]; };
  auto oprev = [&](int e) { return rot(next[rot(e)]); };
  auto lnext = [&](int e) { return rot(next[rot(e ^ 2)]); };
  auto splice = [&](int a, int b) {
    std::swap(next[rot(next[a])], next[rot(next[b])]);
    std::swap(next[a], next[b]);
  };
  auto make_edge = [&](int a, int b) {
    int e = next.size();
    if (reuse.empty()) {
      next.resize(e + 4), from.resize(e / 2 + 2);
    } else {
      e = reuse.back(), reuse.pop_back();
    }
    next[e] = e, next[e + 1] = e + 3, next[e + 2] = e + 2, next[e + 3] = e + 1;
    from[e / 2] = a, from[e / 2 + 1] = b;
    return e;
  };
  // A new edge from the end of a to the start of b.
  auto connect = [&](int a, int b) {
    const int e = make_edge(dest(a), org(b));
    splice(e, lnext(a));
    splice(e ^ 2, b);
    return e;
  };
  auto remove = [&](int e) {
    splice(e, oprev(e));
    splice(e ^ 2, oprev(e ^ 2));
    from[(e & ~3) / 2] = -1;
    reuse.push_back(e & ~3);
  };
  // Triangulates the points [l, r); returns the counterclockwise hull edge out of the leftmost
  // point and the clockwise one out of the rightmost.
  auto solve = [&](this auto&& self, int l, int r) -> std::pair<int, int> {
    if (r - l == 2) {
      const int a = make_edge(l, l + 1);
      return {a, a ^ 2};
    }
    if (r - l == 3) {
      const int a = make_edge(l, l + 1), b = make_edge(l + 1, l + 2);
      splice(a ^ 2, b);
      const long long t = turn(l, l + 1, l + 2);
      if (t == 0) return {a, b ^ 2};
      const int c = connect(b, a);
      return t > 0 ? std::pair{a, b ^ 2} : std::pair{c ^ 2, c};
    }
    const int m = (l + r) / 2;
    auto [ldo, ldi] = self(l, m);
    auto [rdi, rdo] = self(m, r);
    // The lower common tangent of the two halves.
    while (true) {
      if (turn(org(rdi), org(ldi), dest(ldi)) > 0) {
        ldi = lnext(ldi);
      } else if (turn(org(ldi), dest(rdi), org(rdi)) > 0) {
        rdi = next[rdi ^ 2];
      } else {
        break;
      }
    }
    int base = connect(rdi ^ 2, ldi);
    if (org(ldi) == org(ldo)) ldo = base ^ 2;
    if (org(rdi) == org(rdo)) rdo = base;
    // Zip upwards from base, the latest cross edge. Around each end of base the next edge is the
    // candidate, once those whose circle with base holds the end of the edge after them are
    // deleted. The next cross edge goes to the candidate whose circle with base leaves out the
    // other one.
    auto valid = [&](int e) { return turn(dest(e), dest(base), org(base)) > 0; };
    while (true) {
      int lc = next[base ^ 2], rc = oprev(base);
      if (valid(lc)) {
        while (in_circle(dest(base), org(base), dest(lc), dest(next[lc]))) {
          const int t = next[lc];
          remove(lc), lc = t;
        }
      }
      if (valid(rc)) {
        while (in_circle(dest(base), org(base), dest(rc), dest(oprev(rc)))) {
          const int t = oprev(rc);
          remove(rc), rc = t;
        }
      }
      if (!valid(lc) && !valid(rc)) break;
      if (!valid(lc) || (valid(rc) && in_circle(dest(lc), org(lc), org(rc), dest(rc)))) {
        base = connect(rc, base ^ 2);
      } else {
        base = connect(base ^ 2, lc ^ 2);
      }
    }
    return {ldo, rdo};
  };
  if (id.size() >= 2) solve(0, id.size());
  for (int e = 0; e < int(next.size()); e += 4) {
    if (org(e) >= 0) edges.push_back({id[org(e)], id[dest(e)]});
  }
  return edges;
}
