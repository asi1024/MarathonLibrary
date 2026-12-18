#include <gtest/gtest.h>

#include <algorithm>
#include <utility>
#include <vector>

#include "snippets/geometry/segment_intersection.h"

namespace {

using Point = std::pair<long long, long long>;

long long Cross(Point a, Point b) { return a.first * b.second - a.second * b.first; }
long long Dot(Point a, Point b) { return a.first * b.first + a.second * b.second; }
Point Sub(Point a, Point b) { return {a.first - b.first, a.second - b.second}; }

bool OnSegment(Point a, Point b, Point p) {
  return Cross(Sub(a, p), Sub(b, p)) == 0 && Dot(Sub(a, p), Sub(b, p)) <= 0;
}

// By the parameters t = tn / den and u = un / den of the common point of the two lines.
int Naive(Point a, Point b, Point c, Point d) {
  const Point ab = Sub(b, a), cd = Sub(d, c), ac = Sub(c, a);
  long long den = Cross(ab, cd), tn = Cross(ac, cd), un = Cross(ac, ab);
  if (den == 0) {
    return OnSegment(a, b, c) || OnSegment(a, b, d) || OnSegment(c, d, a) || OnSegment(c, d, b)
               ? 0 : -1;
  }
  if (den < 0) den = -den, tn = -tn, un = -un;
  if (tn < 0 || tn > den || un < 0 || un > den) return -1;
  return tn > 0 && tn < den && un > 0 && un < den ? 1 : 0;
}

TEST(SegmentIntersectionTest, AllSegmentsOfASmallGrid) {
  std::vector<Point> p;
  for (int x = 0; x < 4; x++) {
    for (int y = 0; y < 4; y++) p.push_back({x, y});
  }
  for (Point a : p) {
    for (Point b : p) {
      for (Point c : p) {
        for (Point d : p) ASSERT_EQ(SegmentIntersection(a, b, c, d), Naive(a, b, c, d));
      }
    }
  }
}

TEST(SegmentIntersectionTest, LargeCoordinates) {
  const long long m = 1000000000;
  EXPECT_EQ(SegmentIntersection({-m, -m}, {m, m}, {-m, m}, {m, -m}), 1);
  // (m - 1, m - 1) lies on the first segment, (m - 2, m - 1) just beside it.
  EXPECT_EQ(SegmentIntersection({-m, -m}, {m, m}, {-m, m}, {m - 1, m - 1}), 0);
  EXPECT_EQ(SegmentIntersection({-m, -m}, {m, m}, {-m, m}, {m - 2, m - 1}), -1);
}

}  // namespace
