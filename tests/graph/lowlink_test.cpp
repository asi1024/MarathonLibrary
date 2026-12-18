#include <gtest/gtest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "snippets/graph/lowlink.h"

namespace {

using Edges = std::vector<std::pair<int, int>>;

Lowlink Build(int n, const Edges& edges) {
  std::vector<std::vector<int>> g(n);
  for (const auto& [u, v] : edges) {
    g[u].push_back(v);
    g[v].push_back(u);
  }
  return Lowlink(g);
}

// label[v]: the connected component of v without the edge skip_edge and the vertex skip_vertex,
// which is left as a component of its own.
std::vector<int> Labels(int n, const Edges& edges, int skip_edge, int skip_vertex) {
  std::vector<int> label(n);
  std::iota(label.begin(), label.end(), 0);
  for (int i = 0; i < (int)edges.size(); i++) {
    const auto [u, v] = edges[i];
    if (i == skip_edge || u == skip_vertex || v == skip_vertex) continue;
    const int from = label[u], to = label[v];
    std::replace(label.begin(), label.end(), from, to);
  }
  return label;
}

int Count(const std::vector<int>& label) {
  return std::set<int>(label.begin(), label.end()).size();
}

// Small random graphs, sparse enough to be disconnected, with parallel edges and self-loops.
template <class F>
void ForRandomGraphs(F f) {
  std::mt19937 rng(1);
  for (int t = 0; t < 1000; t++) {
    const int n = 1 + rng() % 8, m = rng() % 13;
    Edges edges(m);
    for (auto& [u, v] : edges) u = rng() % n, v = rng() % n;
    f(n, edges);
  }
}

TEST(LowlinkTest, EmptyGraph) {
  const Lowlink lowlink = Build(0, {});
  EXPECT_TRUE(lowlink.ArticulationPoints().empty());
  EXPECT_TRUE(lowlink.BiconnectedComponents().empty());
  EXPECT_TRUE(lowlink.BiconnectedComponentEdges({}).empty());
  EXPECT_TRUE(lowlink.Bridges().empty());
  EXPECT_EQ(lowlink.TwoEdgeConnectedComponents().first, 0);
}

TEST(LowlinkTest, TwoTrianglesSharingAVertexAndATail) {
  const Edges edges = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 2}, {4, 5}};
  const Lowlink lowlink = Build(7, edges);  // 6 is isolated
  EXPECT_EQ(lowlink.ArticulationPoints(), (std::vector<int>{2, 4}));
  EXPECT_EQ(lowlink.Bridges(), (Edges{{4, 5}}));
  EXPECT_EQ(lowlink.BiconnectedComponents().size(), 4u);
  EXPECT_EQ(lowlink.TwoEdgeConnectedComponents().first, 3);
}

TEST(LowlinkTest, ArticulationPointsMatchRemovingEachVertex) {
  ForRandomGraphs([](int n, const Edges& edges) {
    const int count = Count(Labels(n, edges, -1, -1));
    std::vector<int> expected;
    for (int v = 0; v < n; v++) {
      if (Count(Labels(n, edges, -1, v)) - 1 > count) expected.push_back(v);
    }
    EXPECT_EQ(Build(n, edges).ArticulationPoints(), expected);
  });
}

TEST(LowlinkTest, BridgesMatchRemovingEachEdge) {
  ForRandomGraphs([](int n, const Edges& edges) {
    const Lowlink lowlink = Build(n, edges);
    const int count = Count(Labels(n, edges, -1, -1));
    const auto [size, ids] = lowlink.TwoEdgeConnectedComponents();
    std::multiset<std::pair<int, int>> expected, bridges;
    Edges others;
    for (int i = 0; i < (int)edges.size(); i++) {
      const auto [u, v] = edges[i];
      const bool bridge = Count(Labels(n, edges, i, -1)) > count;
      if (bridge) expected.insert(std::minmax(u, v));
      else others.push_back(edges[i]);
      EXPECT_EQ(ids[u] != ids[v], bridge);
    }
    for (const auto& [p, v] : lowlink.Bridges()) {
      EXPECT_EQ(lowlink.parent[v], p);
      bridges.insert(std::minmax(p, v));
    }
    EXPECT_EQ(bridges, expected);
    EXPECT_EQ(size, Count(Labels(n, others, -1, -1)));
  });
}

// Two edges are in the same component iff no vertex separates them.
TEST(LowlinkTest, EdgeSetsMatchSeparationByEachVertex) {
  ForRandomGraphs([](int n, const Edges& edges) {
    const int m = edges.size();
    const Lowlink lowlink = Build(n, edges);
    const auto groups = lowlink.BiconnectedComponents();
    const auto edge_groups = lowlink.BiconnectedComponentEdges(edges);
    ASSERT_EQ(groups.size(), edge_groups.size());
    std::vector<int> group(m, -1);
    std::vector<char> covered(n);
    for (int k = 0; k < (int)groups.size(); k++) {
      std::set<int> ends;
      for (const int i : edge_groups[k]) {
        EXPECT_EQ(group[i], -1);
        group[i] = k;
        ends.insert({edges[i].first, edges[i].second});
      }
      if (ends.empty()) {  // an isolated vertex
        ASSERT_EQ(groups[k].size(), 1u);
        ends.insert(groups[k][0]);
      }
      EXPECT_EQ(groups[k].size(), ends.size());
      EXPECT_EQ(std::set<int>(groups[k].begin(), groups[k].end()), ends);
      for (const int v : groups[k]) covered[v] = true;
    }
    EXPECT_EQ(std::count(covered.begin(), covered.end(), true), n);
    std::vector<std::vector<int>> labels;
    for (int w = 0; w < n; w++) labels.push_back(Labels(n, edges, -1, w));
    for (int i = 0; i < m; i++) {
      const auto [a, b] = edges[i];
      EXPECT_EQ(group[i] == -1, a == b);
      for (int j = 0; j < i; j++) {
        const auto [c, d] = edges[j];
        if (a == b || c == d) continue;
        bool same = true;
        for (int w = 0; w < n; w++) same &= labels[w][a == w ? b : a] == labels[w][c == w ? d : c];
        EXPECT_EQ(group[i] == group[j], same);
      }
    }
  });
}

}  // namespace
