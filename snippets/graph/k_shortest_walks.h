#pragma once

#include <functional>
#include <queue>
#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"
#include "snippets/graph/dijkstra.h"


// Lengths of the k >= 1 shortest walks from s to t, in increasing order (fewer if there are fewer),
// by Eppstein's algorithm in O(M log M + k log k). Costs are nonnegative integers: g[v] holds
// {head, cost}. A walk is given by its detours, the edges off the tree of shortest paths to t that
// it takes; a detour v -> w costs cost + dist[w] - dist[v] extra. heap[v] holds the detours from
// the tree path from v to t, in a persistent leftist heap.
template <class G>
std::vector<long long> KShortestWalks(const G& g, int s, int t, int k) {
  const int n = g.size();
  std::vector<std::pair<int, std::pair<int, long long>>> reversed;
  for (int v = 0; v < n; v++) {
    for (const auto& [u, cost] : g[v]) reversed.push_back({u, {v, cost}});
  }
  const auto [dist, next] = Dijkstra(CsrGraph<std::pair<int, long long>>(n, reversed), t);
  if (dist[s] < 0) return {};
  struct Node { long long key; int head, left, right, rank; };
  std::vector<Node> nodes;
  int fresh = 0;  // nodes from fresh on belong to the heap being built, and change in place
  auto rank = [&](int x) { return x < 0 ? 0 : nodes[x].rank; };
  auto meld = [&](this auto&& self, int a, int b) -> int {
    if (a < 0 || b < 0) return a < 0 ? b : a;
    if (nodes[b].key < nodes[a].key) std::swap(a, b);
    if (a < fresh) {
      const Node copy = nodes[a];
      nodes.push_back(copy);
      a = nodes.size() - 1;
    }
    const int right = self(nodes[a].right, b);
    Node& x = nodes[a];
    x.right = right;
    if (rank(x.left) < rank(x.right)) std::swap(x.left, x.right);
    x.rank = rank(x.right) + 1;
    return a;
  };
  std::vector<int> heap(n, -1), path;
  std::vector<bool> built(n, false);
  for (int v = 0; v < n; v++) {
    for (int u = v; u >= 0 && dist[u] >= 0 && !built[u]; u = next[u]) path.push_back(u);
    while (!path.empty()) {
      const int u = path.back();
      path.pop_back();
      fresh = nodes.size();
      int h = next[u] < 0 ? -1 : heap[next[u]];
      bool tree = next[u] >= 0;  // the tree edge out of u is yet to be skipped
      for (const auto& [w, cost] : g[u]) {
        if (dist[w] < 0) continue;
        const long long key = cost + dist[w] - dist[u];
        if (tree && w == next[u] && key == 0) {
          tree = false;
        } else {
          nodes.push_back({key, w, -1, -1, 1});
          h = meld(h, nodes.size() - 1);
        }
      }
      heap[u] = h;
      built[u] = true;
    }
  }
  // An entry is a walk of length d whose last detour is node x. The next ones replace x by a child
  // of it, or add after x the cheapest detour from its head, the root of heap[head].
  std::vector<long long> lengths = {dist[s]};
  using Entry = std::pair<long long, int>;
  std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> queue;
  if (heap[s] >= 0) queue.push({dist[s] + nodes[heap[s]].key, heap[s]});
  while ((int)lengths.size() < k && !queue.empty()) {
    const auto [d, x] = queue.top();
    queue.pop();
    lengths.push_back(d);
    const Node& node = nodes[x];
    if (heap[node.head] >= 0) queue.push({d + nodes[heap[node.head]].key, heap[node.head]});
    if (node.left >= 0) queue.push({d - node.key + nodes[node.left].key, node.left});
    if (node.right >= 0) queue.push({d - node.key + nodes[node.right].key, node.right});
  }
  return lengths;
}
