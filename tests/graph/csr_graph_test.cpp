#include <gtest/gtest.h>

#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"

namespace {

template <class E>
std::vector<E> Entries(const CsrGraph<E>& g, int v) {
  return std::vector<E>(g[v].begin(), g[v].end());
}

TEST(CsrGraphTest, DefaultIsEmpty) {
  CsrGraph<> g;
  EXPECT_EQ(g.size(), 0);
}

TEST(CsrGraphTest, KeepsVerticesWithoutEdges) {
  CsrGraph<> g(3, {});
  EXPECT_EQ(g.size(), 3);
  for (int v = 0; v < 3; v++) EXPECT_TRUE(g[v].empty());
}

TEST(CsrGraphTest, ListsEntriesInTheOrderGiven) {
  CsrGraph<> g(4, {{2, 0}, {0, 3}, {2, 1}, {0, 1}, {2, 3}});
  EXPECT_EQ(Entries(g, 0), (std::vector<int>{3, 1}));
  EXPECT_TRUE(g[1].empty());
  EXPECT_EQ(Entries(g, 2), (std::vector<int>{0, 1, 3}));
  EXPECT_TRUE(g[3].empty());
}

TEST(CsrGraphTest, HoldsPairEntries) {
  using Entry = std::pair<int, int>;  // {head, id}
  CsrGraph<Entry> g(2, {{0, {1, 0}}, {1, {0, 0}}, {1, {1, 1}}});
  EXPECT_EQ(Entries(g, 0), (std::vector<Entry>{{1, 0}}));
  EXPECT_EQ(Entries(g, 1), (std::vector<Entry>{{0, 0}, {1, 1}}));
}

TEST(CsrGraphTest, AcceptsMultiEdgesAndLoops) {
  CsrGraph<> g(2, {{0, 1}, {0, 1}, {1, 1}});
  EXPECT_EQ(Entries(g, 0), (std::vector<int>{1, 1}));
  EXPECT_EQ(Entries(g, 1), (std::vector<int>{1}));
}

}  // namespace
