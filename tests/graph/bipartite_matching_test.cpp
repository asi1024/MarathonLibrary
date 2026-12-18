#include <gtest/gtest.h>

#include <algorithm>
#include <bit>
#include <random>
#include <utility>
#include <vector>

#include "snippets/graph/bipartite_matching.h"

namespace {

using Graph = std::vector<std::vector<int>>;

// The size of a minimum vertex cover, the right vertices following from each set of left ones.
int CoverSize(const Graph& g) {
  const int n = g.size();
  int best = n;
  for (unsigned s = 0; s < 1u << n; s++) {
    unsigned rights = 0;
    for (int l = 0; l < n; l++) {
      if (s >> l & 1) continue;
      for (const int v : g[l]) rights |= 1u << v;
    }
    best = std::min(best, std::popcount(s) + std::popcount(rights));
  }
  return best;
}

void Check(const Graph& g, int r) {
  const int n = g.size();
  const BipartiteMatching matching(g, r);
  EXPECT_EQ(matching.size, CoverSize(g));

  const auto [cover_l, cover_r] = matching.MinimumVertexCover();
  const auto [free_l, free_r] = matching.MaximumIndependentSet();
  EXPECT_EQ((int)(cover_l.size() + cover_r.size()), matching.size);
  std::vector<char> in_l(n), in_r(r);
  for (const int l : cover_l) in_l[l] = true;
  for (const int v : cover_r) in_r[v] = true;
  for (int l = 0; l < n; l++) {
    for (const int v : g[l]) EXPECT_TRUE(in_l[l] || in_r[v]);
  }

  std::vector<int> others_l, others_r;
  for (int l = 0; l < n; l++) if (!in_l[l]) others_l.push_back(l);
  for (int v = 0; v < r; v++) if (!in_r[v]) others_r.push_back(v);
  EXPECT_EQ(free_l, others_l);
  EXPECT_EQ(free_r, others_r);
  EXPECT_TRUE(std::is_sorted(cover_l.begin(), cover_l.end()));
  EXPECT_TRUE(std::is_sorted(cover_r.begin(), cover_r.end()));
}

TEST(BipartiteMatchingTest, NoVerticesOrNoEdges) {
  Check({}, 0);
  Check({}, 3);
  Check({{}, {}}, 0);
  Check({{}, {}}, 3);
}

TEST(BipartiteMatchingTest, CoverMatchesTheSmallestOfAllOnRandomGraphs) {
  std::mt19937 rng(1);
  for (int t = 0; t < 2000; t++) {
    const int n = 1 + rng() % 7, r = 1 + rng() % 7, m = rng() % 16;
    Graph g(n);
    for (int i = 0; i < m; i++) g[rng() % n].push_back(rng() % r);  // parallel edges too
    Check(g, r);
  }
}

}  // namespace
