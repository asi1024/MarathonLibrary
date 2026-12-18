#include <gtest/gtest.h>

// The snippet relies on snippets/common/prelude.h for the standard headers.
#include <algorithm>
#include <cmath>
#include <random>
#include <utility>
#include <vector>

#define REP(i, n) for (int i = 0; i < (int)(n); i++)

constexpr double PI = 3.14159265358979323846;

// multivariate_normal.h draws from the global `rnd` of the prelude.
struct {
  std::mt19937 rng;
  int next(int n) { return rng() % n; }
  int next(int lo, int hi) { return lo + next(hi - lo + 1); }
  double next(double x) { return rng() / 4294967296.0 * x; }
  double next(double lo, double hi) { return lo + next(hi - lo); }
} rnd;

#include "snippets/util/multivariate_normal.h"

namespace {

using Terms = MultivariateNormal::Terms;

Terms RandomTerms(int n) {
  Terms a(rnd.next(1, 4));  // an index may come up again
  for (auto& [i, p] : a) i = rnd.next(n), p = rnd.next(-2.0, 2.0);
  return a;
}

// The posterior has the inverse covariance P = I / variance + sum of a a^T / r over the
// observations, and P mean = prior mean / variance + sum of a y / r.
TEST(MultivariateNormalTest, ObserveMatchesTheInverseCovariance) {
  REP(t, 50) {
    const int n = rnd.next(1, 8);
    const double prior = rnd.next(-5.0, 5.0), variance = rnd.next(0.5, 4.0);
    MultivariateNormal x(n, prior, variance);
    std::vector<std::vector<double>> inverse(n, std::vector<double>(n, 0));
    std::vector<double> right(n, prior / variance);
    REP(i, n) inverse[i][i] = 1 / variance;
    REP(k, 12) {
      const Terms a = RandomTerms(n);
      const double y = rnd.next(-10.0, 10.0), r = rnd.next(0.1, 3.0);
      x.Observe(a, y, r);
      for (auto [i, p] : a) {
        right[i] += p * y / r;
        for (auto [j, q] : a) inverse[i][j] += p * q / r;
      }
    }
    REP(i, n) {
      double sum = 0;
      REP(j, n) sum += inverse[i][j] * x.mean[j];
      EXPECT_NEAR(sum, right[i], 1e-8);
      REP(j, n) {
        double product = 0;
        REP(k, n) product += inverse[i][k] * x.Cov(k, j);
        EXPECT_NEAR(product, i == j, 1e-8);
      }
    }
  }
}

TEST(MultivariateNormalTest, Estimate) {
  MultivariateNormal x(3, 1, 2);
  x.Cov(0, 1) = x.Cov(1, 0) = 0.5;
  x.mean[2] = 4;
  const auto [mean, variance] = x.Estimate({{0, 1}, {1, -1}, {2, 3}});
  EXPECT_DOUBLE_EQ(mean, 12);
  EXPECT_DOUBLE_EQ(variance, 2 + 2 + 9 * 2 - 2 * 0.5);
  EXPECT_DOUBLE_EQ(x.Estimate({{2, 1}, {2, 2}}).first, x.Estimate({{2, 3}}).first);
  EXPECT_DOUBLE_EQ(x.Estimate({{2, 1}, {2, 2}}).second, x.Estimate({{2, 3}}).second);
}

// The state of a filter is a sum of its first value and of the noises so far, which are unknowns
// that do not move.
TEST(MultivariateNormalTest, FilterMatchesTheStaticUnknowns) {
  REP(t, 20) {
    const int n = rnd.next(1, 4), turns = 6;
    MultivariateNormal filter(n, 1, 2), fixed(n + turns, 0, 1);
    REP(i, n) fixed.mean[i] = 1, fixed.Cov(i, i) = 2;
    // x[i] = row[i] . fixed
    std::vector<std::vector<double>> row(n, std::vector<double>(n + turns, 0));
    REP(i, n) row[i][i] = 1;
    auto expand = [&](const Terms& a) {
      Terms ret;
      for (auto [i, p] : a) REP(j, n + turns) ret.push_back({j, p * row[i][j]});
      return ret;
    };
    REP(turn, turns) {
      std::vector<std::vector<double>> f(n, std::vector<double>(n)), moved(n);
      for (auto& line : f) for (double& v : line) v = rnd.next(-1.0, 1.0);
      filter.Transform(f);
      REP(i, n) {
        moved[i].assign(n + turns, 0);
        REP(j, n) REP(k, n + turns) moved[i][k] += f[i][j] * row[j][k];
      }
      row = moved;
      const Terms noise = RandomTerms(n);
      const double variance = rnd.next(0.0, 2.0);
      filter.AddNoise(noise, variance);
      for (auto [i, p] : noise) row[i][n + turn] += p * std::sqrt(variance);
      const Terms a = RandomTerms(n);
      const double y = rnd.next(-3.0, 3.0), r = rnd.next(0.1, 2.0);
      filter.Observe(a, y, r);
      fixed.Observe(expand(a), y, r);
    }
    REP(i, n) {
      EXPECT_NEAR(filter.mean[i], fixed.Estimate(expand({{i, 1}})).first, 1e-9);
      REP(j, n) {
        const double sum = fixed.Estimate(expand({{i, 1}, {j, 1}})).second;
        const double difference = fixed.Estimate(expand({{i, 1}, {j, -1}})).second;
        EXPECT_NEAR(filter.Cov(i, j), (sum - difference) / 4, 1e-9);
      }
    }
  }
}

TEST(MultivariateNormalTest, SampleHasTheMeanAndTheCovariance) {
  const int n = 4, count = 20000;
  MultivariateNormal x(n, 3, 1);
  x.Observe({{0, 1}, {1, 1}}, 8, 0.1);
  x.Observe({{1, 1}, {2, -2}}, 0, 0.5);
  x.Observe({{2, 1}, {3, 1}}, 5, 1e-12);  // leaves next to no freedom to x[2] + x[3]
  std::vector<double> mean(n, 0);
  std::vector<std::vector<double>> cov(n, std::vector<double>(n, 0));
  for (const std::vector<double>& s : x.Sample(count)) {
    ASSERT_NEAR(s[2] + s[3], 5, 1e-4);
    REP(i, n) {
      mean[i] += s[i] / count;
      REP(j, n) cov[i][j] += (s[i] - x.mean[i]) * (s[j] - x.mean[j]) / count;
    }
  }
  REP(i, n) {
    EXPECT_NEAR(mean[i], x.mean[i], 0.03);
    REP(j, n) EXPECT_NEAR(cov[i][j], x.Cov(i, j), 0.03);
  }
}

}  // namespace
