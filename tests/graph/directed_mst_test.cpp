#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <random>
#include <tuple>
#include <type_traits>
#include <vector>

#include "snippets/graph/directed_mst.h"

namespace {

using Edges = std::vector<std::tuple<int, int, int>>;

static_assert(std::is_same_v<decltype(DirectedMst(1, 0, Edges{}).first), long long>);
static_assert(std::is_same_v<
              decltype(DirectedMst(1, 0, std::vector<std::tuple<int, int, double>>{}).first),
              double>);

constexpr long long kNone = std::numeric_limits<long long>::max();

// The least total over every choice of an edge into each vertex but the root that leaves no cycle,
// or kNone.
long long BruteForce(int n, int root, const Edges& edges) {
  std::vector<std::vector<int>> in(n);
  for (int i = 0; i < (int)edges.size(); i++) {
    const auto [from, to, cost] = edges[i];
    if (from != to && to != root) in[to].push_back(i);
  }
  long long best = kNone;
  std::vector<int> choice(n, 0), parent(n);
  while (true) {
    bool ok = true;
    long long total = 0;
    for (int v = 0; v < n; v++) {
      if (v == root) continue;
      if (in[v].empty()) return kNone;
      const auto [from, to, cost] = edges[in[v][choice[v]]];
      parent[v] = from, total += cost;
    }
    for (int v = 0; v < n && ok; v++) {
      int u = v;
      for (int step = 0; step < n && u != root; step++) u = parent[u];
      ok = u == root;
    }
    if (ok) best = std::min(best, total);
    int v = 0;
    while (v < n && (v == root || ++choice[v] == (int)in[v].size())) choice[v++] = 0;
    if (v == n) return best;
  }
}

TEST(DirectedMstTest, IntCostsAddUpInLongLong) {
  const Edges edges = {{0, 1, 1000000000}, {1, 2, 1000000000}, {2, 3, 1000000000}};
  const auto [total, parent] = DirectedMst(4, 0, edges);
  EXPECT_EQ(total, 3000000000LL);
  EXPECT_EQ(parent, (std::vector<int>{0, 0, 1, 2}));
}

TEST(DirectedMstTest, UnreachableIffParentIsEmpty) {
  EXPECT_TRUE(DirectedMst(2, 0, Edges{}).second.empty());
  EXPECT_TRUE(DirectedMst(3, 0, Edges{{0, 1, 5}, {2, 2, 1}}).second.empty());
  const auto [total, parent] = DirectedMst(2, 0, Edges{{0, 1, -1}});
  EXPECT_EQ(total, -1);
  EXPECT_EQ(parent, (std::vector<int>{0, 0}));
}

// Costs near the ends of int, both signs, with parallel edges and self-loops.
TEST(DirectedMstTest, MatchesBruteForceOnRandomGraphs) {
  std::mt19937 rng(1);
  std::uniform_int_distribution<int> cost(-2000000000, 2000000000);
  for (int t = 0; t < 3000; t++) {
    const int n = 1 + rng() % 6, m = rng() % 14, root = rng() % n;
    Edges edges(m);
    for (auto& [from, to, c] : edges) from = rng() % n, to = rng() % n, c = cost(rng);
    const long long best = BruteForce(n, root, edges);
    const auto [total, parent] = DirectedMst(n, root, edges);
    if (best == kNone) {
      EXPECT_TRUE(parent.empty());
      continue;
    }
    EXPECT_EQ(total, best);
    ASSERT_EQ((int)parent.size(), n);
    EXPECT_EQ(parent[root], root);
    long long sum = 0;
    for (int v = 0; v < n; v++) {
      if (v == root) continue;
      long long least = kNone;
      for (const auto& [from, to, c] : edges) {
        if (from == parent[v] && to == v && from != to) least = std::min<long long>(least, c);
      }
      ASSERT_NE(least, kNone);
      sum += least;
      int u = v;
      for (int step = 0; step < n && u != root; step++) u = parent[u];
      EXPECT_EQ(u, root);
    }
    EXPECT_EQ(sum, best);
  }
}

}  // namespace
