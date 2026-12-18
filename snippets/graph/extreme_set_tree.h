#pragma once

#include <algorithm>
#include <functional>
#include <queue>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>


// The extreme sets of an undirected graph with weights >= 0, the X whose cut is less than that of
// each nonempty proper subset, form a laminar family; for any a >= 0, the minimum of cut(X) + a(X)
// over nonempty X is reached at one of them. This builds a binary tree of 2n - 1 nodes whose sets
// include all of them: the leaves are the vertices, and node n + i merges the last two vertices of
// a minimum degree ordering of the graph contracted so far (Nagamochi). O(n (n + m) log n).
// edges are {u, v, weight}, without self-loops; n >= 1.
template <class T>
class ExtremeSetTree {
public:
  using Sum = std::common_type_t<T, long long>;  // for the sums of weights: long long for int
  std::vector<int> parent;  // -1 at the root 2n - 2; children are less than their parent
  std::vector<Sum> cut;     // the total weight of the edges leaving the set of the node

  ExtremeSetTree(int n, const std::vector<std::tuple<int, int, T>>& edges)
      : parent(2 * n - 1, -1), cut(2 * n - 1) {
    // A node left sits in a slot: id[x] is the node in slot x, slot[v] the slot of the vertex v,
    // members[x] the vertices of slot x and adj[x] the edges leaving it, {vertex, weight}.
    std::vector<int> id(n), slot(n), order(n), done(n, -1);
    std::vector<std::vector<int>> members(n);
    std::vector<std::vector<std::pair<int, T>>> adj(n);
    for (int v = 0; v < n; v++) id[v] = slot[v] = order[v] = v, members[v] = {v};
    for (const auto& [u, v, w] : edges) {
      adj[u].push_back({v, w}), adj[v].push_back({u, w});
      cut[u] += w, cut[v] += w;
    }
    std::vector<Sum> key(n), popped(n), to_z(n);
    using Entry = std::pair<Sum, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<>> heap;
    // The ordering removes order[i] with degree popped[i] into the rest; after a contraction only
    // order[j..] is redone.
    for (int z = n, j = 0; z < 2 * n - 1; z++) {
      const int k = 2 * n - z;
      for (int i = 0; i < j; i++) done[order[i]] = z;
      for (int i = j; i < k; i++) {
        const int x = order[i];
        key[x] = cut[id[x]];
        for (const auto& [u, w] : adj[x]) {
          if (done[slot[u]] == z) key[x] -= w;
        }
        heap.push({key[x], x});
      }
      while (!heap.empty()) {
        const auto [d, x] = heap.top();
        heap.pop();
        if (done[x] == z || d != key[x]) continue;
        done[x] = z;
        order[j] = x, popped[j++] = d;
        for (const auto& [u, w] : adj[x]) {
          const int y = slot[u];
          if (done[y] != z) key[y] -= w, heap.push({key[y], y});
        }
      }
      // Merges the last two, joined by edges of total weight popped[k - 2], into the larger slot.
      int s = order[k - 2], t = order[k - 1];
      parent[id[s]] = parent[id[t]] = z;
      cut[z] = cut[id[s]] + cut[id[t]] - 2 * popped[k - 2];
      if (members[s].size() < members[t].size()) std::swap(s, t);
      for (const int v : members[t]) slot[v] = s;
      members[s].insert(members[s].end(), members[t].begin(), members[t].end());
      adj[s].insert(adj[s].end(), adj[t].begin(), adj[t].end());
      std::vector<int>().swap(members[t]);  // frees the slot t, no longer used
      std::vector<std::pair<int, T>>().swap(adj[t]);
      std::erase_if(adj[s], [&](const auto& e) { return slot[e.first] == s; });
      id[s] = z;
      order[k - 2] = s;
      // A prefix stays a minimum degree ordering while no node removed has more degree than z.
      for (const auto& [u, w] : adj[s]) to_z[slot[u]] += w;
      Sum degree = cut[z];
      for (j = 0; j < k - 2 && popped[j] <= degree; j++) degree -= to_z[order[j]];
      for (const auto& [u, w] : adj[s]) to_z[slot[u]] = 0;
    }
  }

  // A global minimum cut, for n >= 2: {weight, the vertices of one side in increasing order}.
  std::pair<Sum, std::vector<int>> MinimumCut() const {
    const int root = parent.size() - 1, n = root / 2 + 1;
    const int k = std::min_element(cut.begin(), cut.end() - 1) - cut.begin();
    std::vector<char> inside(root + 1);
    for (int x = k; x >= 0; x--) inside[x] = x == k || inside[parent[x]];
    std::vector<int> side;
    for (int v = 0; v < n; v++) {
      if (inside[v]) side.push_back(v);
    }
    return {cut[k], side};
  }
};
