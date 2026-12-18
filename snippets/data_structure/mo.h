#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>


// Mo's algorithm: answers offline queries on ranges [l, r) of [0, n) by moving the ends of one
// range a step at a time, O(n sqrt(q)) steps in total.
//
// Example: the number of distinct values in each range, for a[i] in [0, k).
//
//   Mo mo(n);
//   for (auto [l, r] : queries) mo.AddQuery(l, r);
//   std::vector<int> count(k), result(queries.size());
//   int distinct = 0;  // in the current range
//   auto add = [&](int i) { if (count[a[i]]++ == 0) distinct++; };
//   auto erase = [&](int i) { if (--count[a[i]] == 0) distinct--; };
//   mo.Run(add, add, erase, erase, [&](int j) { result[j] = distinct; });  // j: the j-th query

class Mo {
public:
  int n;
  std::vector<std::pair<int, int>> ranges;

  Mo(int n) : n(n) {}

  inline void AddQuery(int l, int r) { ranges.push_back({l, r}); }

  // add_left(i) and add_right(i) put i into the range at its left and right end, erase_left(i)
  // and erase_right(i) take it out, and answer(j) is called when the range is that of query j.
  template <class AddLeft, class AddRight, class EraseLeft, class EraseRight, class Answer>
  void Run(AddLeft add_left, AddRight add_right, EraseLeft erase_left, EraseRight erase_right,
           Answer answer) const {
    const int q = ranges.size();
    const int block = std::max(1, int(n / std::sqrt(q + 1)));
    std::vector<std::pair<uint64_t, int>> order(q);
    for (int j = 0; j < q; j++) {
      const auto [l, r] = ranges[j];
      const int b = l / block;
      order[j] = {uint64_t(b) << 32 | (b & 1 ? n - r : r), j};
    }
    std::sort(order.begin(), order.end());
    int l = 0, r = 0;
    for (const auto& [key, j] : order) {
      const auto [ql, qr] = ranges[j];
      while (l > ql) add_left(--l);
      while (r < qr) add_right(r++);
      while (l < ql) erase_left(l++);
      while (r > qr) erase_right(--r);
      answer(j);
    }
  }
};
