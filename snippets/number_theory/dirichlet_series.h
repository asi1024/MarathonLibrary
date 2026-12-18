#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>


// The quotients floor(n / i), i = 1..n, in ascending order, about 2 sqrt(n) of them: v is at index
// v - 1 for v <= sqrt(n), and n / i at index size - i. An arithmetic function f is given by its
// prefix sums F(v) = f(1) + ... + f(v) at these points, in this order.
//
// Example: the sums of mu and of phi, as mu * 1 = [n = 1] and phi * 1 = n.
//
//   using mint = atcoder::modint998244353;
//   std::vector<int64_t> q = Quotients(n);
//   const int k = q.size();
//   std::vector<mint> unit(k, 1), one(k), id(k);  // the prefix sums of [n = 1], 1 and n
//   for (int i = 0; i < k; i++) one[i] = q[i], id[i] = mint(q[i]) * (q[i] + 1) / 2;
//   std::vector<mint> mu = DirichletDiv(n, unit, one);  // mu[i] = mu(1) + ... + mu(q[i])
//   std::vector<mint> phi = DirichletDiv(n, id, one);
//   mint result = phi.back();  // phi(1) + ... + phi(n)

inline std::vector<int64_t> Quotients(int64_t n) {
  std::vector<int64_t> q;
  for (int64_t v = 1; v * v <= n; v++) q.push_back(v);
  for (int64_t i = n / (q.size() + 1); i > 0; i--) q.push_back(n / i);
  return q;
}

// The Dirichlet product h = f * g, or with divide the quotient f = h / g (g(1) invertible), of
// arithmetic functions given as Quotients(n) says: (n, f, g, false) gives h, (n, h, g, true) gives
// f. About 3 n^(2/3) steps, 0.55 s for n = 1e12; n < 2^50, and T is an atcoder modint.
//
// H at the quotients depends only on F and G there, so f is taken as F(q) - F(the quotient below
// q) at each quotient q, 0 elsewhere; then H(n / z) is the sum of f(q) g(r) over q r z <= n. A
// triple (q, r, z) is counted by its largest coordinate: if it is q or r, the sum over it for each
// pair of the other two is a difference of F or G; if it is z, f(q) g(r) is added to a range of z.
// The pairs (a, b) with a b max(a, b) <= n serve all three. H(v) for v <= sqrt(n) is a plain
// convolution.
template <class T>
std::vector<T> DirichletMulDiv(int64_t n, const std::vector<T>& x, const std::vector<T>& y,
                               bool divide) {
  const int k = x.size();
  int s = std::sqrt(double(n));
  while (int64_t(s) * s > n) s--;
  while (int64_t(s + 1) * (s + 1) <= n) s++;
  // f(v), F(v) for v <= s and FL[i] = F(n / i) for i <= s; the same for g and h.
  std::vector<T> f(s + 1), F(s + 1), FL(s + 1), g(s + 1), G(s + 1), GL(s + 1), H(s + 1), HL(s + 1);
  for (int v = 1; v <= s; v++) {
    (divide ? H : F)[v] = x[v - 1], (divide ? HL : FL)[v] = x[k - v];
    G[v] = y[v - 1], GL[v] = y[k - v], g[v] = G[v] - G[v - 1];
  }
  const T inv = divide ? T(1) / g[1] : T(0);
  if (divide) {
    for (int v = 1; v <= s; v++) f[v] = H[v] - H[v - 1];
    for (int i = 1; i <= s; i++) {
      f[i] *= inv;
      for (int j = 2; j <= s / i; j++) f[i * j] -= f[i] * g[j];
    }
    for (int v = 1; v <= s; v++) F[v] = F[v - 1] + f[v];
  } else {
    for (int v = 1; v <= s; v++) f[v] = F[v] - F[v - 1];
    for (int i = 1; i <= s; i++) {
      for (int j = 1; j <= s / i; j++) H[i * j] += f[i] * g[j];
    }
    for (int v = 1; v <= s; v++) H[v] += H[v - 1];
  }
  // z largest: f(a) g(b) on z in [max(a, b), n / (a b)], as differences. Those at the starts are
  // summed by max(a, b) up front; those at the ends, negated, are kept below M^2 in end.
  const uint64_t M = T::mod(), M2 = M * M;
  std::vector<T> start(s + 1);
  std::vector<uint64_t> end(s + 2);
  for (int m = 1; m <= s; m++) {
    const int c = std::min<int64_t>(n / m / m, m);
    start[m] = f[m] * G[c] + g[m] * F[std::min(c, m - 1)];
  }
  // q largest: g(a) (F(p) - F(max(b, a - 1))) for (r, z) = (a, b), p = n / (a b); r largest:
  // f(a) (G(p) - G(max(a, b))) for (q, z) = (a, b). Their sum over a goes to part[b], in which
  // F(p) = FL[a b] for a b <= s is taken as 0 while unknown; P and Q sum the subtracted terms.
  std::vector<T> part(s + 1), P(s + 1), Q(s + 1);
  for (int a = 1; a <= s; a++) P[a] = P[a - 1] + g[a] * F[a - 1], Q[a] = Q[a - 1] + f[a] * G[a];
  // p = n / (a b) exactly: (n / b + 1/2) / a is at least 1/(2a) away from an integer.
  std::vector<double> rec(s + 1);
  for (int a = 1; a <= s; a++) rec[a] = 1.0 / a;
  for (int b = 1; b <= s; b++) {
    T sum = 0;
    for (int a = 1; a <= s / b; a++) sum += g[a] * FL[a * b] + f[a] * GL[a * b];
    const double half = n / b + 0.5;
    const uint64_t gb = g[b].val();
    uint64_t lazy = 0;  // below 2 M^2
    int a = s / b + 1;
    for (; a <= s; a++) {
      const int p = half * rec[a];
      if (p < std::max(a, b)) break;
      lazy += uint64_t(g[a].val()) * F[p].val() + uint64_t(f[a].val()) * G[p].val();
      lazy = std::min(lazy, lazy - 2 * M2);
      const uint64_t e = end[p + 1] + M2 - f[a].val() * gb;
      end[p + 1] = std::min(e, e - M2);
    }
    a--;  // the last a with a b max(a, b) <= n
    const int c = std::min(b + 1, s);
    sum -= F[b] * G[std::min(a, c)] + P[std::max(a, c)] - P[c];
    sum -= G[b] * F[std::min(a, b)] + Q[std::max(a, b)] - Q[b];
    part[b] = sum + T(lazy);
  }
  T run = 0;
  for (int z = 1; z <= s; z++) run += start[z] + T(end[z]), part[z] += run;
  if (!divide) {
    HL = part;
  } else {
    // The terms g(a) FL[a b] left out, solved for FL[b] from the largest b down.
    for (int b = s; b > 0; b--) {
      T sum = HL[b] - part[b];
      for (int a = 2; a <= s / b; a++) sum -= g[a] * FL[a * b];
      FL[b] = sum * inv;
    }
  }
  const auto& small = divide ? F : H;
  const auto& large = divide ? FL : HL;
  std::vector<T> res(k);
  for (int v = 1; v <= s; v++) res[v - 1] = small[v];
  for (int i = 1; i <= k - s; i++) res[k - i] = large[i];
  return res;
}

// h = f * g.
template <class T>
std::vector<T> DirichletMul(int64_t n, const std::vector<T>& f, const std::vector<T>& g) {
  return DirichletMulDiv(n, f, g, false);
}

// f = h / g; the Dirichlet inverse of g with h all 1, the prefix sums of [n = 1].
template <class T>
std::vector<T> DirichletDiv(int64_t n, const std::vector<T>& h, const std::vector<T>& g) {
  return DirichletMulDiv(n, h, g, true);
}
