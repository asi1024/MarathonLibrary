#pragma once

#include <utility>
#include <vector>


// A longest path of a tree with nonnegative costs, by two sweeps in O(n). g[v] holds {head, cost}
// in both directions. Returns {length, vertices of the path from one end to the other}.
template <class G>
std::pair<long long, std::vector<int>> TreeDiameter(const G& g) {
  const int n = g.size();
  std::vector<long long> dist(n);
  std::vector<int> parent(n), order(n);
  // Distances and parents from s in BFS order; returns the farthest vertex.
  auto farthest = [&](int s) {
    dist[s] = 0, parent[s] = -1, order[0] = s;
    int best = s;
    for (int head = 0, tail = 1; head < tail; head++) {
      const int v = order[head];
      if (dist[v] > dist[best]) best = v;
      for (const auto& [u, cost] : g[v]) {
        if (u == parent[v]) continue;
        dist[u] = dist[v] + cost, parent[u] = v, order[tail++] = u;
      }
    }
    return best;
  };
  const int v = farthest(farthest(0));
  std::vector<int> path;
  for (int u = v; u >= 0; u = parent[u]) path.push_back(u);
  return {dist[v], std::move(path)};
}
