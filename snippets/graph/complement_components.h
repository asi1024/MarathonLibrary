#pragma once

#include <numeric>
#include <utility>
#include <vector>


// The connected components of the complement of an undirected graph in O(n + m). g[v] lists the
// neighbours of v as int.
template <class G>
std::vector<std::vector<int>> ComplementComponents(const G& g) {
  const int n = g.size();
  std::vector<int> rest(n), mark(n, -1);  // rest: the vertices in no component yet
  std::iota(rest.begin(), rest.end(), 0);
  std::vector<std::vector<int>> groups;
  while (!rest.empty()) {
    std::vector<int> group = {rest.back()};
    rest.pop_back();
    // A scan of rest from v costs O(1) per vertex moved to the group, plus O(deg v) for the rest.
    for (size_t i = 0; i < group.size() && !rest.empty(); i++) {
      const int v = group[i];
      for (const int u : g[v]) mark[u] = v;
      size_t kept = 0;
      for (const int u : rest) {
        if (mark[u] == v) {
          rest[kept++] = u;
        } else {
          group.push_back(u);
        }
      }
      rest.resize(kept);
    }
    groups.push_back(std::move(group));
  }
  return groups;
}
