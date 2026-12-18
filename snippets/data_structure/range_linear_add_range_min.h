#pragma once

#include <algorithm>
#include <cassert>
#include <limits>
#include <vector>


// a_i += b i + c on a range and the minimum of a range, in O(log^2 n) each. A segment tree whose
// node keeps the bridge of the lower convex hull of the points (i, a_i) below it: the edge from
// the left child to the right one. Adding a linear function keeps every hull, so updates only
// recompute the bridges above the ends of the range. Differences of values times n must fit in
// long long.
class RangeLinearAddRangeMin {
public:
  struct Node {
    int lx, rx;        // the ends of the bridge, lx == rx at a leaf
    long long ly, ry;  // and their values
    long long b, c;    // b x + c to add below
  };
  int n;
  std::vector<Node> nodes;

  RangeLinearAddRangeMin(const std::vector<long long>& a) : n(a.size()), nodes(4 * n) {
    if (n > 0) Build(1, 0, n, a);
  }

  // a_i += b i + c for i in [l, r).
  void Add(int l, int r, long long b, long long c) {
    assert(0 <= l && l <= r && r <= n);
    if (l < r) Add(1, 0, n, l, r, b, c);
  }

  long long Min(int l, int r) {
    assert(0 <= l && l < r && r <= n);
    return Min(1, 0, n, l, r);
  }

  void Build(int k, int l, int r, const std::vector<long long>& a) {
    if (r - l == 1) {
      nodes[k] = {l, l, a[l], a[l], 0, 0};
      return;
    }
    const int m = (l + r) / 2;
    Build(2 * k, l, m, a);
    Build(2 * k + 1, m, r, a);
    Pull(k, m);
  }

  void Apply(int k, long long b, long long c) {
    Node& v = nodes[k];
    v.ly += b * v.lx + c;
    v.ry += b * v.rx + c;
    v.b += b;
    v.c += c;
  }

  void Push(int k) {
    Apply(2 * k, nodes[k].b, nodes[k].c);
    Apply(2 * k + 1, nodes[k].b, nodes[k].c);
    nodes[k].b = nodes[k].c = 0;
  }

  void Add(int k, int l, int r, int ql, int qr, long long b, long long c) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) return Apply(k, b, c);
    Push(k);
    const int m = (l + r) / 2;
    Add(2 * k, l, m, ql, qr, b, c);
    Add(2 * k + 1, m, r, ql, qr, b, c);
    Pull(k, m);
  }

  long long Min(int k, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return std::numeric_limits<long long>::max();
    if (ql <= l && r <= qr) {  // down the hull to where its slope turns nonnegative
      long long b = 0, c = 0;  // added below k
      while (nodes[k].lx != nodes[k].rx) {
        const Node& v = nodes[k];
        const bool right = v.ry - v.ly + b * (v.rx - v.lx) < 0;
        b += v.b;
        c += v.c;
        k = 2 * k + right;
      }
      return nodes[k].ly + b * nodes[k].lx + c;
    }
    Push(k);
    const int m = (l + r) / 2;
    return std::min(Min(2 * k, l, m, ql, qr), Min(2 * k + 1, m, r, ql, qr));
  }

  // The bridge of node k, whose children split at m, by descending both children at once
  // (Overmars and van Leeuwen). With ab and cd the bridges of u and w, the end of the bridge in u
  // is right of ab if the bridge is steeper than ab, which holds if all of w lies above ab; that
  // in w is left of cd if the bridge is less steep than cd, if all of u lies above cd.
  void Pull(int k, int m) {
    int u = 2 * k, w = 2 * k + 1;
    long long ub = 0, uc = 0, wb = 0, wc = 0;  // added below u and w
    while (true) {
      const Node& p = nodes[u];
      const Node& q = nodes[w];
      const long long ax = p.lx, ay = p.ly + ub * ax + uc, bx = p.rx, by = p.ry + ub * bx + uc;
      const long long cx = q.lx, cy = q.ly + wb * cx + wc, dx = q.rx, dy = q.ry + wb * dx + wc;
      if (ax == bx && cx == dx) break;
      int to_u = -1, to_w = -1;  // the child of u or w to go to
      if (ax == bx) {
        to_w = (dx - cx) * (ay - cy) - (dy - cy) * (ax - cx) < 0;  // a below cd
      } else if (cx == dx) {
        to_u = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax) >= 0;  // c above ab
      } else if ((by - ay) * (dx - cx) >= (dy - cy) * (bx - ax)) {
        if ((bx - ax) * (dy - ay) - (by - ay) * (dx - ax) <= 0) {  // d below ab
          to_u = 0;
        } else {
          to_w = 1;
        }
      } else {  // cd is steeper: if it is above ab at m, all of w is; else all of u is above cd
        const __int128 ab = (__int128)ay * (bx - m) - (__int128)by * (ax - m);
        const __int128 cd = (__int128)cy * (dx - m) - (__int128)dy * (cx - m);
        if (cd * (bx - ax) >= ab * (dx - cx)) {
          to_u = 1;
        } else {
          to_w = 0;
        }
      }
      if (to_u >= 0) {
        ub += p.b;
        uc += p.c;
        u = 2 * u + to_u;
      } else {
        wb += q.b;
        wc += q.c;
        w = 2 * w + to_w;
      }
    }
    const Node& p = nodes[u];
    const Node& q = nodes[w];
    nodes[k].lx = p.lx;
    nodes[k].ly = p.ly + ub * p.lx + uc;
    nodes[k].rx = q.lx;
    nodes[k].ry = q.ly + wb * q.lx + wc;
  }
};
