#pragma once

#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>


// Minimum Steiner tree of the terminals in an undirected graph with nonnegative costs, by the
// Dreyfus-Wagner DP in O(3^K N + 2^K M log M) for K terminals. edges[i] = {a, b, cost}. Returns
// {total cost, edge ids of the tree}, or {-1, {}} if the terminals are not connected.
template <class T>
std::pair<long long, std::vector<int>> MinimumSteinerTree(
    int n, const std::vector<std::tuple<int, int, T>>& edges, const std::vector<int>& terminals) {
  // dp[s * n + v]: the cheapest tree with v and the terminals in s, a subset of all but the last.
  // It is two trees joined at v, one with the terminals split[s * n + v], or edge via[s * n + v]
  // added to a tree at its other end.
  const int k = terminals.size() - 1;
  if (k <= 0) return {0, {}};
  const int full = (1 << k) - 1;
  constexpr long long INF = std::numeric_limits<long long>::max() / 2;
  std::vector<long long> dp((full + 1) * n, INF);
  std::vector<int> split((full + 1) * n, 0), via((full + 1) * n, -1);
  std::vector<std::vector<std::pair<int, int>>> adj(n);  // {neighbour, edge id}
  for (int i = 0; i < (int)edges.size(); i++) {
    const auto [a, b, cost] = edges[i];
    adj[a].push_back({b, i});
    adj[b].push_back({a, i});
  }
  for (int i = 0; i < k; i++) dp[(n << i) + terminals[i]] = 0;
  using Entry = std::pair<long long, int>;
  std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> queue;
  for (int s = 1; s <= full; s++) {
    long long* cur = &dp[s * n];
    for (int t = (s - 1) & s; t > 0; t = (t - 1) & s) {
      if (!(t & s & -s)) continue;  // each split once, by the side with the lowest terminal
      const long long *x = &dp[t * n], *y = &dp[(s ^ t) * n];
      for (int v = 0; v < n; v++) {
        if (x[v] + y[v] < cur[v]) cur[v] = x[v] + y[v], split[s * n + v] = t;
      }
    }
    for (int v = 0; v < n; v++) if (cur[v] < INF) queue.push({cur[v], v});
    while (!queue.empty()) {
      const auto [d, v] = queue.top();
      queue.pop();
      if (d != cur[v]) continue;
      for (const auto& [u, e] : adj[v]) {
        const long long next = d + std::get<2>(edges[e]);
        if (next < cur[u]) cur[u] = next, via[s * n + u] = e, queue.push({next, u});
      }
    }
  }
  const int root = terminals[k];
  if (dp[full * n + root] >= INF) return {-1, {}};
  std::vector<int> tree, stack = {full * n + root};
  std::vector<bool> used(edges.size(), false);
  while (!stack.empty()) {
    const int x = stack.back(), s = x / n, v = x % n;
    stack.pop_back();
    if (via[x] >= 0) {
      const auto [a, b, cost] = edges[via[x]];
      if (!used[via[x]]) used[via[x]] = true, tree.push_back(via[x]);
      stack.push_back(s * n + (a ^ b ^ v));
    } else if (split[x] > 0) {
      stack.push_back(split[x] * n + v);
      stack.push_back((s ^ split[x]) * n + v);
    }
  }
  return {dp[full * n + root], std::move(tree)};
}
