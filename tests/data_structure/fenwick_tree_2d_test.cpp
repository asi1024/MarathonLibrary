#include <gtest/gtest.h>

#include <random>
#include <utility>
#include <vector>

#include "snippets/data_structure/fenwick_tree_2d.h"

namespace {

struct Point {
  int x, y;
  long long w;
};

std::vector<std::pair<int, int>> RandomPoints(std::mt19937& rng, int n) {
  std::vector<std::pair<int, int>> points(n);
  for (auto& [x, y] : points) {
    x = int(rng() % 13) - 6;
    y = int(rng() % 13) - 6;
  }
  return points;
}

// The (x, y) where tree.Exact holds: the points, and maybe a few more.
std::vector<std::pair<int, int>> ExactCells(const FenwickTree2D<long long>& tree,
                                            const std::vector<std::pair<int, int>>& points) {
  std::vector<std::pair<int, int>> cells;
  for (int x = -7; x <= 7; x++) {
    for (int y = -7; y <= 7; y++) {
      if (tree.Exact(x, y)) cells.push_back({x, y});
    }
  }
  for (const auto& [x, y] : points) EXPECT_TRUE(tree.Exact(x, y));
  return cells;
}

TEST(FenwickTree2DTest, PointAddRectangleSumMatchesBruteForce) {
  std::mt19937 rng(1);
  for (int t = 0; t < 200; t++) {
    const std::vector<std::pair<int, int>> points = RandomPoints(rng, rng() % 30);
    FenwickTree2D<long long> tree(points);
    const std::vector<std::pair<int, int>> cells = ExactCells(tree, points);
    std::vector<Point> added;
    for (int q = 0; q < 40 && !cells.empty(); q++) {
      if (rng() % 2) {
        const auto [x, y] = cells[rng() % cells.size()];
        const long long w = int(rng() % 201) - 100;
        tree.Add(x, y, w);
        added.push_back({x, y, w});
      } else {
        int l = int(rng() % 17) - 8, r = int(rng() % 17) - 8;
        int d = int(rng() % 17) - 8, u = int(rng() % 17) - 8;
        if (l > r) std::swap(l, r);
        if (d > u) std::swap(d, u);
        long long sum = 0;
        for (const auto& [x, y, w] : added) {
          if (l <= x && x < r && d <= y && y < u) sum += w;
        }
        ASSERT_EQ(tree.Sum(l, d, r, u), sum);
      }
    }
  }
}

TEST(FenwickTree2DTest, RectangleAddPointGetMatchesBruteForce) {
  std::mt19937 rng(2);
  for (int t = 0; t < 200; t++) {
    const std::vector<std::pair<int, int>> points = RandomPoints(rng, rng() % 30);
    FenwickTree2D<long long> tree(points);
    const std::vector<std::pair<int, int>> cells = ExactCells(tree, points);
    struct Rectangle {
      int l, d, r, u;
      long long w;
    };
    std::vector<Rectangle> added;
    for (int q = 0; q < 40 && !cells.empty(); q++) {
      if (rng() % 2) {
        int l = int(rng() % 17) - 8, r = int(rng() % 17) - 8;
        int d = int(rng() % 17) - 8, u = int(rng() % 17) - 8;
        if (l > r) std::swap(l, r);
        if (d > u) std::swap(d, u);
        const long long w = int(rng() % 201) - 100;
        tree.Add(l, d, r, u, w);
        added.push_back({l, d, r, u, w});
      } else {
        const auto [x, y] = cells[rng() % cells.size()];
        long long sum = 0;
        for (const auto& [l, d, r, u, w] : added) {
          if (l <= x && x < r && d <= y && y < u) sum += w;
        }
        ASSERT_EQ(tree.Get(x, y), sum);
      }
    }
  }
}

TEST(FenwickTree2DTest, ExactFailsOffThePoints) {
  const FenwickTree2D<long long> tree({{0, 0}, {2, 5}, {2, 7}});
  EXPECT_FALSE(tree.Exact(1, 0));  // x of no point
  EXPECT_FALSE(tree.Exact(3, 5));  // past the last x
  EXPECT_FALSE(tree.Exact(2, 6));  // y of no point
  EXPECT_FALSE(tree.Exact(2, 8));  // past the last y
  EXPECT_FALSE(tree.Exact(0, 5));  // node 0 holds the points at x = 0 only
}

}  // namespace
