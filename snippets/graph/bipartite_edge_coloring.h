#pragma once

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

#include "snippets/graph/bipartite_matching.h"
#include "snippets/graph/csr_graph.h"


// Colours the edges of a bipartite multigraph so that edges sharing a vertex differ, with as many
// colours as the maximum degree: Euler walks halve an even degree, and a perfect matching
// (Hopcroft-Karp) comes off an odd one. O(M sqrt(M) log M).
class BipartiteEdgeColoring {
public:
  int num_colors = 0;
  std::vector<int> color;  // of each edge, in [0, num_colors)

  // edges[i] = {a, b} joins the left vertex a < l and the right vertex b < r.
  BipartiteEdgeColoring(int l, int r, const std::vector<std::pair<int, int>>& edges) {
    std::vector<int> group_l(l), group_r(r);  // the degree of each vertex, then its group
    for (const auto& [a, b] : edges) group_l[a]++, group_r[b]++;
    const int d = num_colors = std::max(std::ranges::max(group_l), std::ranges::max(group_r));
    // Merges vertices into groups of degree at most d, two consecutive groups exceeding it, so
    // that each side has at most 2M / d + 1 of them; then adds edges to make it d-regular.
    auto merge = [d](std::vector<int>& group) {
      std::vector<int> degree;
      for (int& x : group) {
        if (degree.empty() || degree.back() + x > d) degree.push_back(0);
        degree.back() += x;
        x = degree.size() - 1;
      }
      return degree;
    };
    std::vector<int> degree_l = merge(group_l), degree_r = merge(group_r);
    n = std::max(degree_l.size(), degree_r.size());
    degree_l.resize(n);
    degree_r.resize(n);
    for (const auto& [a, b] : edges) ends.push_back({group_l[a], group_r[b]});
    for (int a = 0, b = 0; a < n; a++) {
      for (; degree_l[a] < d; degree_l[a]++, degree_r[b]++) {
        while (degree_r[b] == d) b++;
        ends.push_back({a, b});
      }
    }
    color.resize(ends.size());
    std::vector<int> ids(ends.size());
    std::iota(ids.begin(), ids.end(), 0);
    Solve(std::move(ids), d, 0);
    color.resize(edges.size());
  }

private:
  int n;  // vertices on each side of the regular graph
  std::vector<std::pair<int, int>> ends;  // {left, right} of each edge, the added ones last

  // Colours the edges ids, a degree-d regular graph, with c, c + 1, ..., c + d - 1.
  void Solve(std::vector<int> ids, int d, int c) {
    if (d <= 1) {
      for (const int e : ids) color[e] = c;
      return;
    }
    if (d % 2 == 1) {
      std::vector<std::pair<int, int>> sub;
      for (const int e : ids) sub.push_back(ends[e]);
      BipartiteMatching matching(CsrGraph<int>(n, sub), n);
      std::vector<int> rest;
      for (const int e : ids) {
        const auto [a, b] = ends[e];
        if (matching.left[a] == b) {
          color[e] = c;
          matching.left[a] = -1;
        } else {
          rest.push_back(e);
        }
      }
      Solve(std::move(rest), d - 1, c + 1);
      return;
    }
    // Closed walks along unused edges, alternating between the halves, which leaves each vertex
    // half of its edges in each: the right vertex b is n + b here.
    std::vector<std::pair<int, int>> entries;  // {vertex, k} for the edge ids[k]
    for (int k = 0; k < (int)ids.size(); k++) {
      entries.push_back({ends[ids[k]].first, k});
      entries.push_back({n + ends[ids[k]].second, k});
    }
    const CsrGraph<int> g(2 * n, entries);
    std::vector<int> next(g.start.begin(), g.start.end() - 1), half[2];
    std::vector<char> used(ids.size());
    for (int s = 0; s < 2 * n; s++) {
      for (int x = s, parity = 0;;) {
        while (next[x] < g.start[x + 1] && used[g.adj[next[x]]]) next[x]++;
        if (next[x] == g.start[x + 1]) break;
        const int k = g.adj[next[x]];
        used[k] = true;
        half[parity].push_back(ids[k]);
        parity ^= 1;
        const auto [a, b] = ends[ids[k]];
        x = x == a ? n + b : a;
      }
    }
    Solve(std::move(half[0]), d / 2, c);
    Solve(std::move(half[1]), d / 2, c + d / 2);
  }
};
