#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <numeric>
#include <utility>
#include <vector>


// The convex layers of distinct points in O(n log^2 n): layer[i] = k when point i lies on the
// boundary of the convex hull (edges included) of the points left after removing the layers 0,
// ..., k - 1. A segment tree over the points in (x, y) order keeps, at each node, the bridges of
// the upper and lower hulls of its points over its middle (Overmars and van Leeuwen); a layer is
// read off the root, removed, and the bridges above it recomputed level by level. Exact for |x|,
// |y| <= 1e9: cross products fit in int64_t, and the meeting point of two lines is compared in
// __int128.
inline std::vector<int> ConvexLayers(const std::vector<std::pair<long long, long long>>& ps) {
  const int n = ps.size(), size = std::bit_ceil(unsigned(std::max(n, 2)));
  std::vector<int> ord(n);
  std::iota(ord.begin(), ord.end(), 0);
  std::ranges::sort(ord, [&](int i, int j) { return ps[i] < ps[j]; });
  std::vector<long long> x(n), y(n);
  for (int i = 0; i < n; i++) x[i] = ps[ord[i]].first, y[i] = ps[ord[i]].second;
  auto cross = [&](int a, int b, int c) {
    return (x[b] - x[a]) * (y[c] - y[a]) - (y[b] - y[a]) * (x[c] - x[a]);
  };
  // eff[v]: v if both children of v have points left, else the node with the same points, 0 if
  // none. bridge[h][v] = {i, j}: the edge of the upper (h = 0) or lower (h = 1) hull of node v
  // from point i of its left half to point j of its right half; {i, i} at the leaf of point i.
  // Hulls are inclusive: the bridge is the shortest one when points are collinear.
  std::vector<int> eff(2 * size);
  std::vector<std::pair<int, int>> bridge[2];
  bridge[0].resize(2 * size);
  for (int i = 0; i < n; i++) eff[size + i] = size + i, bridge[0][size + i] = {i, i};
  bridge[1] = bridge[0];
  // Narrow down from the children of v to the bridge, one node a step on either side: ab and cd
  // are edges of the two current hulls, and each case rules out a half of one of them.
  auto pull = [&](int v, int h) {
    const long long s = h ? -1 : 1;  // the lower hull is the upper one with orientations reversed
    const int m = 2 * v + 1;         // f: the first point position of the right half
    const int f = (m << (std::countl_zero(unsigned(m)) - std::countl_zero(unsigned(size)))) - size;
    int l = eff[2 * v], r = eff[2 * v + 1];
    while (true) {
      const auto [a, b] = bridge[h][l];
      const auto [c, d] = bridge[h][r];
      if (a == b && c == d) break;
      const long long abc = s * cross(a, b, c), bcd = s * cross(b, c, d);
      if (abc > 0) {  // c above ab
        l = eff[2 * l];
      } else if (bcd > 0) {  // b above cd
        r = eff[2 * r + 1];
      } else if (a == b) {
        r = eff[2 * r];
      } else if (c == d) {
        l = eff[2 * l + 1];
      } else {
        // The lines ab and cd meet at (abc d + bad c) / (abc + bad), abc + bad >= 0: the bridge
        // starts at b or after if they meet before f in (x, y) order, else ends at c or before.
        const long long bad = s * cross(b, a, d);
        const __int128 mx = (__int128)abc * (x[d] - x[f]) + (__int128)bad * (x[c] - x[f]);
        const __int128 my = (__int128)abc * (y[d] - y[f]) + (__int128)bad * (y[c] - y[f]);
        if (abc + bad == 0 || mx < 0 || (mx == 0 && my < 0)) {
          l = eff[2 * l + 1];
        } else {
          r = eff[2 * r];
        }
      }
    }
    bridge[h][v] = {l - size, r - size};
  };
  // Removing points keeps a bridge whose two ends are left: its line still supports the rest.
  auto update = [&](int v, bool all) {
    const int l = eff[2 * v], r = eff[2 * v + 1];
    eff[v] = l && r ? v : l ? l : r;
    for (int h = 0; h < 2; h++) {
      const auto [i, j] = bridge[h][v];
      if (eff[v] == v && (all || !eff[size + i] || !eff[size + j])) pull(v, h);
    }
  };
  for (int v = size - 1; v > 0; v--) update(v, true);
  // Appends the points of hull h in order; {u, lo, hi} is the part of the hull of node u from
  // position lo to hi.
  std::vector<int> layer(n), chain;
  std::vector<std::array<int, 3>> stack;
  auto collect = [&](int h) {
    for (stack = {{eff[1], -1, n}}; !stack.empty();) {
      auto [u, lo, hi] = stack.back();
      stack.pop_back();
      while (u < size) {
        const auto [i, j] = bridge[h][u];
        if (hi <= i) {
          u = eff[2 * u];
        } else if (lo >= j) {
          u = eff[2 * u + 1];
        } else {
          stack.push_back({eff[2 * u + 1], j, hi});
          u = eff[2 * u], hi = i;
        }
      }
      chain.push_back(u - size);
    }
  };
  for (int k = 0, rest = n; rest > 0; k++) {
    chain.clear();
    collect(0);
    const int m = chain.size();
    collect(1);
    std::inplace_merge(chain.begin(), chain.begin() + m, chain.end());
    chain.erase(std::unique(chain.begin(), chain.end()), chain.end());
    rest -= chain.size();
    // Remove the layer, then update its ancestors level by level.
    for (int& i : chain) {
      layer[ord[i]] = k;
      eff[size + i] = 0;
      i = (size + i) / 2;
    }
    while (true) {
      chain.erase(std::unique(chain.begin(), chain.end()), chain.end());
      for (int v : chain) update(v, false);
      if (chain[0] == 1) break;
      for (int& v : chain) v /= 2;
    }
  }
  return layer;
}
