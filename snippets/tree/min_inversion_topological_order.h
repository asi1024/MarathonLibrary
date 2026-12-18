#pragma once

#include <numeric>
#include <vector>

#include <atcoder/dsu>


// A topological order of a tree from root (each vertex after its parent) that minimizes the sum of
// c[u] * d[v] over the pairs with v before u, for c, d >= 0, in O(n log n). An entry of g[v] is the
// head of an edge. Ratios are compared exactly, so sum(c) * sum(d) must fit in T.
template <class G, class T>
std::vector<int> MinInversionTopologicalOrder(const G& g, int root, std::vector<T> c,
                                              std::vector<T> d) {
  const int n = g.size();
  std::vector<int> order{root}, parent(n, -1);
  order.reserve(n);
  for (int i = 0; i < n; i++) {
    for (const int u : g[order[i]]) {
      if (u != parent[order[i]]) parent[u] = order[i], order.push_back(u);
    }
  }
  // Blocks of vertices, each with the sums c[h], d[h] at its head h, its vertices linked from h by
  // next up to tail[h], and top[leader] = h. The block of largest c / d goes right after the block
  // of its parent. One of c = d = 0, with no ratio, may go there at any time: it goes at once.
  std::vector<int> next(n, -1), tail(n), top(n);
  std::iota(tail.begin(), tail.end(), 0);
  top = tail;
  atcoder::dsu dsu(n);
  auto join = [&](int v) {
    const int h = top[dsu.leader(parent[v])];
    c[h] += c[v], d[h] += d[v];
    next[tail[h]] = v, tail[h] = tail[v];
    top[dsu.merge(h, v)] = h;
    return h;
  };
  // The blocks but root's in a binary heap, largest c / d first; block h is heap[pos[h]].
  struct Entry { T c, d; int h; };
  std::vector<Entry> heap;
  std::vector<int> pos(n);
  auto put = [&](int i, const Entry& e) { heap[i] = e, pos[e.h] = i; };
  auto sift = [&](int i, Entry e) {  // puts e at i and moves it up or down to its place
    auto before = [](const Entry& a, const Entry& b) { return a.c * b.d > b.c * a.d; };
    for (; i > 0 && before(e, heap[(i - 1) / 2]); i = (i - 1) / 2) put(i, heap[(i - 1) / 2]);
    for (int j = 2 * i + 1; j < (int)heap.size(); i = j, j = 2 * i + 1) {
      if (j + 1 < (int)heap.size() && before(heap[j + 1], heap[j])) j++;
      if (!before(heap[j], e)) break;
      put(i, heap[j]);
    }
    put(i, e);
  };
  for (int i = 1; i < n; i++) {
    const int v = order[i];
    if (c[v] == 0 && d[v] == 0) {
      join(v);
    } else {
      heap.emplace_back();
      sift(heap.size() - 1, {c[v], d[v], v});
    }
  }
  while (!heap.empty()) {
    const int v = heap[0].h;
    const Entry last = heap.back();
    heap.pop_back();
    if (!heap.empty()) sift(0, last);
    const int h = join(v);
    if (h != root) sift(pos[h], {c[h], d[h], h});
  }
  std::vector<int> result;
  for (int v = root; v >= 0; v = next[v]) result.push_back(v);
  return result;
}
