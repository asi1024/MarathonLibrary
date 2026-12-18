#pragma once

#include <utility>


// The order of std::atan2(y, x), from just above -pi up to pi, the origin counting as 0, for
// std::sort(p.begin(), p.end(), ArgumentLess()) or std::set<P, ArgumentLess>; points of the same
// argument are equivalent. The lower half-plane, then the origin and the positive x-axis, then
// the rest, each by cross products. Exact for |x|, |y| <= 2e9: the products fit in long long.
struct ArgumentLess {
  bool operator()(const std::pair<long long, long long>& a,
                  const std::pair<long long, long long>& b) const {
    const int ha = Half(a), hb = Half(b);
    if (ha != hb) return ha < hb;
    return a.first * b.second - a.second * b.first > 0;
  }
  static int Half(const std::pair<long long, long long>& p) {
    return p.second < 0 ? 0 : p.second == 0 && p.first >= 0 ? 1 : 2;
  }
};
