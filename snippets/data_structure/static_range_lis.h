#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

#include <atcoder/fenwicktree>


// Lengths of the longest strictly increasing subsequences of ranges of a sequence a, offline, in
// O(n log^2 n + q log n) time by Tiskin's seaweeds. Ranking a by a[i], ties by decreasing i,
// gives a permutation p of [0, n) with the same LIS on every range, p = a if a is one.
//
// In the n x n grid with a match in row n - 1 - p[i] (from the bottom) of each column i, strands
// start at the left of each row t (numbered t) and the top of each column i (n + i), go right or
// down, turn at the matches and cross elsewhere unless they have crossed before. seaweed[s] is
// where strand s ends: the bottom of column i (i) or the right of row t (n + t). The LIS of
// p[l, r) is r - l minus the number of i in [l, r) with seaweed[n + i] < r.
class StaticRangeLis {
public:
  int n;
  std::vector<int> seaweed;

  template <class T = int>
  StaticRangeLis(const std::vector<T>& a) : n(a.size()) {
    // rows[i] = n - 1 - p[i]: the rank of i by a[i] descending, ties by increasing i.
    std::vector<int> order(n), rows(n), buf(16 * n);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int i, int j) { return a[j] < a[i]; });
    for (int t = 0; t < n; t++) rows[order[t]] = t;
    seaweed = Seaweed(rows, buf.data());
  }

  // The LIS lengths of a[l, r) for the queries {l, r}.
  std::vector<int> Query(const std::vector<std::pair<int, int>>& queries) const {
    std::vector<int> order(queries.size()), result(queries.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(),
              [&](int a, int b) { return queries[a].first > queries[b].first; });
    atcoder::fenwick_tree<int> ends(n);
    int i = n;
    for (int j : order) {
      const auto [l, r] = queries[j];
      for (; i > l; i--) {
        if (seaweed[n + i - 1] < n) ends.add(seaweed[n + i - 1], 1);
      }
      result[j] = r - l - ends.sum(0, r);
    }
    return result;
  }

  // The strands of the grid whose column i has its match in row rows[i].
  static std::vector<int> Seaweed(const std::vector<int>& rows, int* buf) {
    const int n = rows.size();
    std::vector<int> braid(2 * n);
    if (n <= 32) {  // comb cell by cell; strands meet out of their starting order iff crossed
      std::vector<int> down(n);
      std::iota(down.begin(), down.end(), n);
      for (int t = n - 1; t >= 0; t--) {
        int right = t;
        for (int i = 0; i < n; i++) {
          if (rows[i] == t || right > down[i]) std::swap(right, down[i]);
        }
        braid[right] = n + t;
      }
      for (int i = 0; i < n; i++) braid[down[i]] = i;
      return braid;
    }
    // The columns [0, m) and [m, n), each with the rows of its matches, compressed.
    const int m = n / 2, k = n - m;
    std::vector<int> half(n), rank(n), ids[2], sub[2];
    for (int i = 0; i < n; i++) half[rows[i]] = i >= m;
    for (int t = 0; t < n; t++) {
      rank[t] = ids[half[t]].size();
      ids[half[t]].push_back(t);
    }
    for (int i = 0; i < n; i++) sub[i >= m].push_back(rank[rows[i]]);
    const std::vector<int>& left = ids[0];
    const std::vector<int>& right = ids[1];
    const std::vector<int> a = Seaweed(sub[0], buf), b = Seaweed(sub[1], buf);
    // Through the left half, strand s ends at the bottom or crosses the middle at row middle[s];
    // to[t] is where the strand at row t of the middle ends. Rows pass the other half straight.
    std::vector<int> middle(n + m, -1), to(n), taken(2 * n);
    for (int s = 0; s < 2 * m; s++) {
      const int from = s < m ? left[s] : n + s - m;
      if (a[s] < m) {
        braid[from] = a[s];
      } else {
        middle[from] = left[a[s] - m];
      }
    }
    for (int t : right) middle[t] = t;
    for (int t : left) to[t] = n + t;
    for (int s = 0; s < 2 * k; s++) {
      const int end = b[s] < k ? m + b[s] : n + right[b[s] - k];
      if (s < k) {
        to[right[s]] = end;
      } else {
        braid[n + m + s - k] = end;
        taken[end] = 1;
      }
    }
    // The n strands through the middle, compressed, as the product of the two halves.
    std::vector<int> from, p, q(n), ends, index(2 * n), r(n);
    for (int s = 0; s < n + m; s++) {
      if (middle[s] < 0) continue;
      from.push_back(s);
      p.push_back(middle[s]);
    }
    for (int e = m; e < 2 * n; e++) {
      if (taken[e]) continue;
      index[e] = ends.size();
      ends.push_back(e);
    }
    for (int t = 0; t < n; t++) q[t] = index[to[t]];
    Mul(n, p.data(), q.data(), r.data(), buf);
    for (int x = 0; x < n; x++) braid[from[x]] = ends[r[x]];
    return braid;
  }

  // r = p q for braids of n strands, combed so that two strands cross at most once: the
  // (min, +) product of the matrices #{i' >= i : p[i'] < j}, by Tiskin's steady ant.
  // buf holds 16 n ints.
  static void Mul(int n, const int* p, const int* q, int* r, int* buf) {
    if (n == 1) {
      r[0] = 0;
      return;
    }
    if (n == 2) {
      r[0] = p[0] | q[0];
      r[1] = !r[0];
      return;
    }
    // The low and high halves of the middle index [0, h) and [h, n), compressed.
    const int h = n / 2;
    int *q_inv = buf, *row = buf + n, *col = buf + 2 * n;
    int *sub_p = buf + 3 * n, *sub_q = buf + 4 * n, *sub_r = buf + 5 * n;
    for (int j = 0; j < n; j++) q_inv[q[j]] = j;
    for (int i = 0, lo = 0, hi = h; i < n; i++) {
      if (p[i] < h) {
        row[lo] = i;
        sub_p[lo++] = p[i];
      } else {
        row[hi] = i;
        sub_p[hi++] = p[i] - h;
      }
    }
    for (int k = 0, lo = 0, hi = h; k < n; k++) {
      if (q_inv[k] < h) {
        col[lo] = k;
        sub_q[q_inv[k]] = lo++;
      } else {
        col[hi] = k;
        sub_q[q_inv[k]] = hi++ - h;
      }
    }
    Mul(h, sub_p, sub_q, sub_r, buf + 6 * n);
    Mul(n - h, sub_p + h, sub_q + h, sub_r + h, buf + 6 * n);
    // The two products together put a point in each row i, at column col_of[i]. With delta(i, k)
    // = #{high points above and left of (i, k)} - #{low points below and right}, nondecreasing
    // in both, r keeps the low points where delta <= 0, the high ones where delta > 0, and puts
    // one where the boundary turns from up to right. The ant walks it from the bottom left.
    int *col_of = sub_p, *row_of = sub_q;
    for (int a = 0; a < n; a++) col_of[row[a]] = col[a < h ? sub_r[a] : h + sub_r[a]];
    for (int i = 0; i < n; i++) row_of[col_of[i]] = i;
    for (int k = 0, i = n, delta = 0; k < n; k++) {
      const bool lo = q_inv[k] < h;
      if ((row_of[k] >= i) == lo) delta++;
      while (delta > 0) {
        i--;
        if ((col_of[i] > k) == (p[i] < h)) delta--;
      }
      if ((row_of[k] < i) == lo) {
        r[row_of[k]] = k;
      } else {
        r[i] = k;
      }
    }
  }
};
