#pragma once

#include <type_traits>
#include <vector>


// Transforms of f indexed by the subsets of [0, n), of size 2^n, in place in O(2^n n), and the
// convolutions they give. T is a modint, or any type with + - *. A pair is updated as y = y + x,
// not y += x: the branch in the += of atcoder's modint keeps the loop from vectorising.

// op(f[k], f[k + w]) for every k without bit w, B at a time, w a multiple of B. A fixed trip
// count, and no dependence between the pairs, let the compiler vectorise the inner loop at -O2.
template <int B, class T, class Op>
void BitwiseLevel(std::vector<T>& f, int w, Op op) {
  const int n = f.size();
  for (int i = 0; i < n; i += 2 * w) {
    for (int j = i; j < i + w; j += B) {
#pragma GCC ivdep
      for (int k = j; k < j + B; k++) op(f[k], f[k + w]);
    }
  }
}

// op(f[k], f[k + w]) for every k without bit w, for w = 1, 2, 4, ..., f.size() / 2.
template <class T, class Op>
void BitwiseButterflies(std::vector<T>& f, Op op) {
  const int n = f.size();
  if (n > 1) BitwiseLevel<1>(f, 1, op);
  if (n > 2) BitwiseLevel<2>(f, 2, op);
  if (n > 4) BitwiseLevel<4>(f, 4, op);
  for (int w = 8; w < n; w *= 2) BitwiseLevel<8>(f, w, op);
}

// f[s] <- the sum of f[t] over the subsets t of s.
template <class T>
void SubsetZeta(std::vector<T>& f) {
  BitwiseButterflies(f, [](T& x, T& y) { y = y + x; });
}

// The inverse of SubsetZeta.
template <class T>
void SubsetMobius(std::vector<T>& f) {
  BitwiseButterflies(f, [](T& x, T& y) { y = y - x; });
}

// f[s] <- the sum of f[t] over the supersets t of s.
template <class T>
void SupersetZeta(std::vector<T>& f) {
  BitwiseButterflies(f, [](T& x, T& y) { x = x + y; });
}

// The inverse of SupersetZeta.
template <class T>
void SupersetMobius(std::vector<T>& f) {
  BitwiseButterflies(f, [](T& x, T& y) { x = x - y; });
}

// f[s] <- the sum of (-1)^|s & t| f[t] over all t. Applied twice, it multiplies f by its size.
template <class T>
void WalshHadamard(std::vector<T>& f) {
  BitwiseButterflies(f, [](T& x, T& y) {
    const T a = x, b = y;
    x = a + b, y = a - b;
  });
}

// c[k] = the sum of a[i] b[j] over i | j = k, for a and b of the same size 2^n.
template <class T>
std::vector<T> OrConvolution(std::vector<T> a, std::vector<T> b) {
  SubsetZeta(a);
  SubsetZeta(b);
  for (size_t i = 0; i < a.size(); i++) a[i] *= b[i];
  SubsetMobius(a);
  return a;
}

// c[k] = the sum of a[i] b[j] over i & j = k, for a and b of the same size 2^n.
template <class T>
std::vector<T> AndConvolution(std::vector<T> a, std::vector<T> b) {
  SupersetZeta(a);
  SupersetZeta(b);
  for (size_t i = 0; i < a.size(); i++) a[i] *= b[i];
  SupersetMobius(a);
  return a;
}

// c[k] = the sum of a[i] b[j] over i ^ j = k, for a and b of the same size 2^n; T is a modint of
// odd modulus, or floating point, to divide by 2^n, or an integer type that holds 2^n times the sum
// of |a[i]| times the sum of |b[j]|, divided exactly at the end.
template <class T>
std::vector<T> XorConvolution(std::vector<T> a, std::vector<T> b) {
  WalshHadamard(a);
  WalshHadamard(b);
  const T inv = std::is_integral_v<T> ? T(1) : T(1) / T(a.size());
  for (size_t i = 0; i < a.size(); i++) a[i] *= b[i] * inv;
  WalshHadamard(a);
  if constexpr (std::is_integral_v<T>) {
    for (T& x : a) x /= T(a.size());
  }
  return a;
}
