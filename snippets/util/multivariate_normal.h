#pragma once


// Bayesian estimation of n unknown reals x from noisy observations: x has a normal distribution,
// with mean[i] and Cov(i, j), and each observation narrows it. With Transform and AddNoise for an x
// that moves between observations, this is the Kalman filter.
//
// Terms, such as {{i, 1.0}, {j, -0.5}}, stand for a sum a . x = 1.0 * x[i] - 0.5 * x[j]; an index
// may come up again, and its coefficients add up.
//
// Example: the lengths of the roads, from the total length of each path taken.
//
//   MultivariateNormal road(m, 5000, 2000 * 2000.0);  // before any: 5000, give or take 2000
//   MultivariateNormal::Terms path;
//   for (int e : edges) path.push_back({e, 1});
//   road.Observe(path, total, sq(0.1 * total));       // read with a deviation of 10%
//   auto [mean, variance] = road.Estimate(path);      // what a path would come to
//   for (const std::vector<double>& length : road.Sample(100)) {}  // possible lengths of the roads
//
// Example: a drone at position x[0] with velocity x[1], whose position is read each turn.
//
//   MultivariateNormal drone(2, 0, 100);
//   drone.Transform({{1, 1}, {0, 1}});  // x[0] += x[1]
//   drone.AddNoise({{1, 1}}, 0.01);     // the wind changes x[1] with variance 0.01
//   drone.mean[1] += accel;             // a known push
//   drone.Observe({{0, 1}}, y, 4);      // y is x[0] with variance 4

class MultivariateNormal {
public:
  using Terms = std::vector<std::pair<int, double>>;

  int n;
  std::vector<double> mean;

  // Independent unknowns, each of the given mean and variance.
  MultivariateNormal(int n, double mean, double variance) : n(n), mean(n, mean), cov(n * n, 0) {
    REP(i, n) Cov(i, i) = variance;
  }

  inline double& Cov(int i, int j) { return cov[i * n + j]; }
  inline double Cov(int i, int j) const { return cov[i * n + j]; }

  // The mean and the variance of a . x, in O(|a|^2).
  std::pair<double, double> Estimate(const Terms& a) const {
    double m = 0, v = 0;
    for (auto [i, p] : a) {
      m += p * mean[i];
      for (auto [j, q] : a) v += p * q * Cov(i, j);
    }
    return {m, v};
  }

  // Takes in the observation y = a . x + noise of mean 0 and of the given variance, which must be
  // positive, in O(n (n + |a|)).
  void Observe(const Terms& a, double y, double variance) {
    std::vector<double> c(n, 0);  // the covariance of each x[i] with y
    for (auto [j, p] : a) REP(i, n) c[i] += p * Cov(j, i);
    double diff = y, v = variance;  // y - its mean, the variance of y
    for (auto [i, p] : a) diff -= p * mean[i], v += p * c[i];
    REP(i, n) mean[i] += c[i] * (diff / v);
    AddOuter(c, -1 / v);
  }

  // x += a * w for a random w of mean 0 and of the given variance, in O(n^2).
  void AddNoise(const Terms& a, double variance) {
    std::vector<double> dense(n, 0);
    for (auto [i, p] : a) dense[i] += p;
    AddOuter(dense, variance);
  }

  // x = f x for an n x n matrix f, in O(n^3).
  void Transform(const std::vector<std::vector<double>>& f) {
    std::vector<double> new_mean(n, 0), fc(n * n, 0), new_cov(n * n, 0);
    REP(i, n) REP(j, n) {
      new_mean[i] += f[i][j] * mean[j];
      REP(k, n) fc[i * n + k] += f[i][j] * Cov(j, k);
    }
    REP(i, n) REP(j, n) REP(k, n) new_cov[i * n + j] += fc[i * n + k] * f[j][k];
    mean = new_mean, cov = new_cov;
  }

  // Draws count values of x, each in O(n^2) after O(n^3) for a Cholesky decomposition.
  std::vector<std::vector<double>> Sample(int count) const {
    // The Cholesky decomposition cov = u^T u, with u in the upper triangle.
    std::vector<double> u = cov;
    REP(j, n) {
      double* row = &u[j * n];
      const double scale = row[j] > 0 ? 1 / std::sqrt(row[j]) : 0;
      for (int i = j; i < n; i++) row[i] *= scale;
      for (int k = j + 1; k < n; k++) {
        const double w = row[k];
        for (int i = k; i < n; i++) u[k * n + i] -= w * row[i];
      }
    }
    std::vector<std::vector<double>> ret(count, mean);
    for (std::vector<double>& x : ret) {
      REP(j, n) {
        // A standard normal variable, by the Box-Muller transform.
        const double z = std::sqrt(-2 * std::log(1 - rnd.next(1.0))) * std::cos(rnd.next(2 * PI));
        for (int i = j; i < n; i++) x[i] += z * u[j * n + i];
      }
    }
    return ret;
  }

private:
  std::vector<double> cov;  // symmetric

  // cov += w c c^T.
  void AddOuter(const std::vector<double>& c, double w) {
    REP(i, n) {
      const double wc = w * c[i];
      double* row = &cov[i * n];
      REP(j, n) row[j] += wc * c[j];
    }
  }
};
