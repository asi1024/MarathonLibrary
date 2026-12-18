#include <gtest/gtest.h>

#include <cmath>
#include <random>
#include <utility>
#include <vector>

#include "snippets/geometry/point_in_polygon.h"

namespace {

using Point = std::pair<long long, long long>;

// By the angle that the boundary turns around p: odd multiples of 2 pi are inside.
int Naive(const std::vector<Point>& polygon, Point p) {
  const int n = polygon.size();
  double angle = 0;
  for (int i = 0; i < n; i++) {
    const auto [ax, ay] = polygon[i];
    const auto [bx, by] = polygon[(i + 1) % n];
    const long long ux = ax - p.first, uy = ay - p.second, vx = bx - p.first, vy = by - p.second;
    const long long cross = ux * vy - uy * vx, dot = ux * vx + uy * vy;
    if (cross == 0 && dot <= 0) return 0;
    angle += std::atan2(double(cross), double(dot));
  }
  return std::llround(angle / (2 * std::acos(-1.0))) % 2 != 0 ? 1 : -1;
}

TEST(PointInPolygonTest, RandomPolygons) {
  std::mt19937 rng(1);
  for (int t = 0; t < 1000; t++) {
    const int size = 1 + rng() % 5;
    std::vector<Point> polygon(1 + rng() % 8);
    for (auto& [x, y] : polygon) x = rng() % (size + 1), y = rng() % (size + 1);
    for (int x = -1; x <= size + 1; x++) {
      for (int y = -1; y <= size + 1; y++) {
        ASSERT_EQ(PointInPolygon(polygon, {x, y}), Naive(polygon, {x, y}));
      }
    }
  }
}

TEST(PointInPolygonTest, ConcavePolygon) {
  // An L, clockwise: the ray from (1, 1) to the right runs along an edge.
  const std::vector<Point> l = {{0, 0}, {0, 4}, {2, 4}, {2, 1}, {5, 1}, {5, 0}};
  EXPECT_EQ(PointInPolygon(l, {1, 1}), 1);
  EXPECT_EQ(PointInPolygon(l, {3, 1}), 0);
  EXPECT_EQ(PointInPolygon(l, {3, 2}), -1);
  EXPECT_EQ(PointInPolygon(l, {-1, 1}), -1);
}

TEST(PointInPolygonTest, LargeCoordinates) {
  const long long m = 1000000000;
  const std::vector<Point> triangle = {{-m, -m}, {m, m}, {-m, m}};
  EXPECT_EQ(PointInPolygon(triangle, {m - 1, m - 1}), 0);
  EXPECT_EQ(PointInPolygon(triangle, {m - 2, m - 1}), 1);
  EXPECT_EQ(PointInPolygon(triangle, {m - 1, m - 2}), -1);
}

TEST(PointInPolygonTest, NoVertices) { EXPECT_EQ(PointInPolygon({}, {0, 0}), -1); }

}  // namespace
