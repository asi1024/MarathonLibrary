#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <tuple>
#include <type_traits>
#include <vector>

#include "snippets/graph/extreme_set_tree.h"

namespace {

using Edges = std::vector<std::tuple<int, int, long long>>;
using IntEdges = std::vector<std::tuple<int, int, int>>;

static_assert(std::is_same_v<decltype(ExtremeSetTree<int>::cut), std::vector<long long>>);
static_assert(std::is_same_v<decltype(ExtremeSetTree<int>(1, {}).MinimumCut().first), long long>);

template <class E>
long long CutWeight(const E& edges, unsigned side) {
  long long sum = 0;
  for (const auto& [u, v, w] : edges) {
    if ((side >> u & 1) != (side >> v & 1)) sum += w;
  }
  return sum;
}

TEST(ExtremeSetTreeTest, MinimumCutMatchesTheLeastOfAllOnRandomGraphs) {
  std::mt19937 rng(1);
  for (int t = 0; t < 3000; t++) {
    const int n = 2 + rng() % 7, m = rng() % 16;  // disconnected ones too
    Edges edges;
    for (int i = 0; i < m; i++) {
      const int u = rng() % n, v = rng() % n;
      if (u != v) edges.push_back({u, v, rng() % 10});
    }
    long long best = CutWeight(edges, 1);
    for (unsigned side = 1; side + 1 < 1u << n; side++) {
      best = std::min(best, CutWeight(edges, side));
    }

    const auto [weight, vertices] = ExtremeSetTree<long long>(n, edges).MinimumCut();
    EXPECT_EQ(weight, best);
    EXPECT_TRUE(std::is_sorted(vertices.begin(), vertices.end()));
    unsigned side = 0;
    for (const int v : vertices) side |= 1u << v;
    EXPECT_NE(side, 0u);
    EXPECT_NE(side, (1u << n) - 1);
    EXPECT_EQ(CutWeight(edges, side), best);
  }
}

TEST(ExtremeSetTreeTest, IntWeightsAddUpInLongLong) {
  const IntEdges edges = {{0, 1, 2000000000}, {1, 2, 2000000000}, {2, 0, 2000000000}};
  const ExtremeSetTree<int> tree(3, edges);
  EXPECT_EQ(tree.MinimumCut().first, 4000000000LL);
  EXPECT_EQ(tree.cut[0], 4000000000LL);
}

TEST(ExtremeSetTreeTest, MinimumCutMatchesTheLeastOfAllWithLargeIntWeights) {
  std::mt19937 rng(2);
  for (int t = 0; t < 1000; t++) {
    const int n = 2 + rng() % 6, m = rng() % 16;
    IntEdges edges;
    for (int i = 0; i < m; i++) {
      const int u = rng() % n, v = rng() % n;
      if (u != v) edges.push_back({u, v, int(rng() % 2000000001)});
    }
    long long best = CutWeight(edges, 1);
    for (unsigned side = 1; side + 1 < 1u << n; side++) {
      best = std::min(best, CutWeight(edges, side));
    }

    const auto [weight, vertices] = ExtremeSetTree<int>(n, edges).MinimumCut();
    EXPECT_EQ(weight, best);
    unsigned side = 0;
    for (const int v : vertices) side |= 1u << v;
    EXPECT_EQ(CutWeight(edges, side), best);
  }
}

}  // namespace
