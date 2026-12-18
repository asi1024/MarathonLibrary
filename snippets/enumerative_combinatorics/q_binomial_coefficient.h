#pragma once

#include <vector>


// The q-binomial coefficients [n, k]_q mod a prime p, for n <= n_max < p, in O(n_max) to build and
// O(1) per query, by the q-Lucas theorem: with d the order of q (n_max + 1 if larger or q = 0),
// [n, k]_q = C(n / d, k / d) [n % d, k % d]_q, and [a, b]_q = Q(a) / (Q(b) Q(a - b)) for a, b < d,
// with Q(a) the product of the 1 - q^i for 1 <= i <= a, none of them 0. q = 1 gives d = 1 and the
// binomial coefficients.
template <class mint>
class QBinomialCoefficient {
public:
  int d;
  std::vector<mint> fact, ifact, qfact, iqfact;

  QBinomialCoefficient(mint q, int n_max) : iqfact{1} {
    mint power = 1;
    for (d = 1; d <= n_max && (power *= q) != 1; d++) iqfact.push_back(1 - power);
    ifact.resize(n_max / d + 1);
    for (int i = 1; i <= n_max / d; i++) ifact[i] = mint::raw(i);
    ifact[0] = 1;
    Build(fact, ifact), Build(qfact, iqfact);
  }

  // [n, k]_q, 0 unless 0 <= k <= n.
  mint Get(int n, int k) const {
    if (k < 0 || k > n || k % d > n % d) return 0;
    const int a = n / d, b = k / d, x = n % d, y = k % d;
    return fact[a] * ifact[b] * ifact[a - b] * qfact[x] * iqfact[y] * iqfact[x - y];
  }

private:
  // f[i] = g[1] g[2] ... g[i], then g[i] = 1 / f[i], for g[i] != 0 the factors and g[0] = 1.
  static void Build(std::vector<mint>& f, std::vector<mint>& g) {
    const int n = g.size();
    f.resize(n);
    f[0] = 1;
    for (int i = 1; i < n; i++) f[i] = f[i - 1] * g[i];
    mint x = f[n - 1].inv();
    for (int i = n - 1; i > 0; i--) {
      const mint factor = g[i];
      g[i] = x, x *= factor;
    }
  }
};
