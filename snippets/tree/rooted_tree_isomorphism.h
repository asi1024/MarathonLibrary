#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <utility>
#include <vector>


// Classes of the subtrees of a tree from root under isomorphism, in O(n log n): id[v] == id[u] iff
// the subtrees of v and u are isomorphic, and the ids are 0, 1, ..., K - 1, 0 for a single vertex.
// An entry of g[v] is the head of an edge. A class is the sorted list of the classes of the
// children, found in a hash table and compared in full, so the result is exact.
template <class G>
std::vector<int> RootedTreeIsomorphism(const G& g, int root) {
  const int n = g.size();
  // BFS order: the children of order[i] are order[start[i], start[i + 1]).
  std::vector<int> order{root}, parent(n, -1), start(n + 1, n);
  order.reserve(n);
  for (int i = 0; i < n; i++) {
    const int v = order[i];
    start[i] = order.size();
    for (const int u : g[v]) {
      if (u != parent[v]) parent[u] = v, order.push_back(u);
    }
  }
  // From the leaves up, label[start[i], start[i + 1]) gets the classes of the children of order[i],
  // sorted, and is then left alone: rep[k] is the position of the first vertex of class k.
  const int bits = std::bit_width(2u * n);  // more than 2n slots
  std::vector<std::pair<uint64_t, int>> table(size_t(1) << bits, {0, -1});  // {hash, class}
  std::vector<int> label(n), rep, id(n);
  for (int i = n - 1; i >= 0; i--) {
    const auto first = label.begin() + start[i], last = label.begin() + start[i + 1];
    std::sort(first, last);
    uint64_t h = last - first;
    for (auto it = first; it != last; ++it) h = (h + *it) * 0x9e3779b97f4a7c15;
    auto same = [&](int k) {
      const int r = rep[k];
      return std::equal(first, last, label.begin() + start[r], label.begin() + start[r + 1]);
    };
    auto j = h >> (64 - bits);
    while (table[j].second >= 0 && (table[j].first != h || !same(table[j].second))) {
      j = (j + 1) & (table.size() - 1);
    }
    if (table[j].second < 0) table[j] = {h, int(rep.size())}, rep.push_back(i);
    label[i] = id[order[i]] = table[j].second;
  }
  return id;
}
