#pragma once

#include <algorithm>
#include <bit>
#include <vector>


// The permutation tree (common interval decomposition tree) of a permutation p of 0, ..., n - 1,
// in O(n log n). An interval of positions is connected if its values are consecutive; the nodes
// are the connected intervals [left[k], right[k]) that cross no other. They are in preorder: node
// 0 is the root [0, n), parent[k] < k, siblings from left to right, and a subtree is a range of
// nodes. A node is linear if every run of its children is connected, as a leaf is; the others,
// prime, have at least 4 children.
class PermutationTree {
public:
  std::vector<int> parent, left, right;
  std::vector<bool> linear;

  PermutationTree(const std::vector<int>& p) {
    const int n = p.size(), size = std::bit_ceil(unsigned(std::max(n, 1)));
    // At step i, over l <= i: max(p[l..i]) - min(p[l..i]) + l, which is at least i, with equality
    // iff [l, i] is connected; l > i keeps l. seg[k] is the minimum below k minus that below its
    // parent, so no lazy values need pushing.
    std::vector<int> seg(2 * size);
    auto pull = [&](int k) {
      const int m = std::min(seg[2 * k], seg[2 * k + 1]);
      seg[2 * k] -= m, seg[2 * k + 1] -= m, seg[k] += m;
      return m;
    };
    auto add = [&](int from, int to, int x) {  // on [from, to)
      for (int a = from + size, b = to + size; a < b; a >>= 1, b >>= 1) {
        if (a & 1) seg[a++] += x;
        if (b & 1) seg[--b] += x;
      }
      // Pull up both ends; above their lowest common ancestor only while something changes.
      int a = (from + size) >> 1, b = (to - 1 + size) >> 1;
      for (; a != b; a >>= 1, b >>= 1) pull(a), pull(b);
      pull(a);
      for (a >>= 1; a > 0 && pull(a) != 0; a >>= 1) {}
    };
    for (int i = 0; i < size; i++) seg[size + i] = i;
    for (int k = size - 1; k > 0; k--) pull(k);

    // Nodes in the order they are made, positions first: [l[k], r[k]) holds the values
    // [lo[k], hi[k]]; last[k] is the last child of a linear node, -1 for a leaf or a prime node.
    std::vector<int> l(2 * n), r(2 * n), lo(2 * n), hi(2 * n), last(2 * n, -1), up(2 * n, -1);
    int count = n;
    auto join = [&](int c, int k) {  // makes k a child of c
      up[k] = c;
      l[c] = std::min(l[c], l[k]), r[c] = std::max(r[c], r[k]);
      lo[c] = std::min(lo[c], lo[k]), hi[c] = std::max(hi[c], hi[k]);
    };
    auto make = [&](int k) {  // a new parent of k
      const int c = count++;
      l[c] = l[k], r[c] = r[k], lo[c] = lo[k], hi[c] = hi[k];
      up[k] = c;
      return c;
    };
    auto adjacent = [&](int a, int b) { return hi[a] + 1 == lo[b] || hi[b] + 1 == lo[a]; };
    // The nodes without a parent from left to right, and monotone stacks of positions over which
    // the maximum and the minimum of p[l..i] are constant, -1 at the bottom.
    std::vector<int> stack, maxs{-1}, mins{-1};
    for (int i = 0; i < n; i++) {
      while (maxs.size() > 1 && p[maxs.back()] < p[i]) {
        const int j = maxs.back();
        maxs.pop_back();
        add(maxs.back() + 1, j + 1, p[i] - p[j]);
      }
      while (mins.size() > 1 && p[mins.back()] > p[i]) {
        const int j = mins.back();
        mins.pop_back();
        add(mins.back() + 1, j + 1, p[j] - p[i]);
      }
      maxs.push_back(i), mins.push_back(i);
      int k = 1;  // down to the leftmost l with [l, i] connected
      while (k < size) k = 2 * k + (seg[2 * k] != 0);
      const int least = k - size;

      // Merge the leaf i with the nodes on its left while [least, i] covers them.
      int now = i;
      l[i] = i, r[i] = i + 1, lo[i] = hi[i] = p[i];
      while (!stack.empty() && l[stack.back()] >= least) {
        const int t = stack.back();
        stack.pop_back();
        if (last[t] >= 0 && adjacent(last[t], now)) {  // now continues the linear node t
          join(t, now), last[t] = now, now = t;
        } else if (adjacent(t, now)) {
          const int c = make(t);
          join(c, now), last[c] = now, now = c;
        } else {  // a prime node, of the fewest nodes from the stack that make it connected
          const int c = make(now);
          join(c, t);
          for (; hi[c] - lo[c] != r[c] - l[c] - 1; stack.pop_back()) join(c, stack.back());
          now = c;
        }
      }
      stack.push_back(now);
    }

    // Preorder: by left end, then the larger first. Of the nodes with one left end, each is the
    // first child of the next, which was made after it.
    std::vector<int> start(n + 1), id(count);
    for (int k = 0; k < count; k++) start[l[k] + 1]++;
    for (int i = 0; i < n; i++) start[i + 1] += start[i];
    for (int k = count - 1; k >= 0; k--) id[k] = start[l[k]]++;
    parent.resize(count), left.resize(count), right.resize(count), linear.resize(count);
    for (int k = 0; k < count; k++) {
      parent[id[k]] = up[k] < 0 ? -1 : id[up[k]];
      left[id[k]] = l[k], right[id[k]] = r[k], linear[id[k]] = k < n || last[k] >= 0;
    }
  }
};
