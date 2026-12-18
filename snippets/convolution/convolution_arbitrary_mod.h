#pragma once

#include <array>
#include <cstdint>
#include <type_traits>
#include <utility>
#include <vector>

#include <atcoder/convolution>
#include <atcoder/modint>


// The convolution of a and b in T, a modint of any modulus such as atcoder::modint1000000007, or
// an unsigned integer type for mod 2^64 or 2^32. The exact values, below max(a) max(b) min(n, m),
// are taken mod K primes by atcoder::convolution and put together in T by Garner's algorithm, so
// they must be below the product of the primes: about 2^89 for K = 3, 2^148 for K = 5. K is K0 if
// given, else 5 for a 64-bit integer T (mod 2^64 for min(n, m) <= 2^20) and 3 otherwise. In
// O(K (n + m) log(n + m)) time, for n + m - 1 <= 2^23.
template <int K0 = 0, class T>
std::vector<T> ConvolutionArbitraryMod(const std::vector<T>& a, const std::vector<T>& b) {
  constexpr int K = K0 ? K0 : std::is_integral_v<T> && sizeof(T) == 8 ? 5 : 3;
  // Below 2^30, so that a sum of five products of residues fits in 64 bits.
  static constexpr uint32_t P[] = {998244353, 897581057, 880803841, 754974721, 645922817};
  static_assert(1 <= K && K <= 5);
  const int n = a.size(), m = b.size();
  if (n == 0 || m == 0) return {};
  // The exact values are t[0] + t[1] P[0] + t[2] P[0] P[1] + ..., t[k] < P[k].
  std::array<std::vector<uint32_t>, K> t;
  std::vector<T> c(n + m - 1);
  T weight = 1;  // P[0] ... P[k - 1] in T
  auto digit = [&]<int k>(std::integral_constant<int, k>) {
    using mint = atcoder::static_modint<P[k]>;
    auto residues = [](const std::vector<T>& v) {
      std::vector<mint> r(v.size());
      for (size_t i = 0; i < v.size(); i++) {
        if constexpr (std::is_integral_v<T>) {
          r[i] = v[i];
        } else {
          r[i] = v[i].val();
        }
      }
      return r;
    };
    const auto x = atcoder::convolution(residues(a), residues(b));
    // t[k] = (x - t[0] - t[1] P[0] - ...) / (P[0] ... P[k - 1]) mod P[k], as
    // x coef[k] + t[0] coef[0] + ... + t[k - 1] coef[k - 1].
    mint prefix = 1;
    for (int j = 0; j < k; j++) prefix *= P[j];
    const mint inv = prefix.inv();
    std::array<uint64_t, k + 1> coef;
    coef[k] = inv.val();
    mint w = -inv;  // -P[0] ... P[j - 1] / (P[0] ... P[k - 1])
    for (int j = 0; j < k; j++) {
      coef[j] = w.val();
      w *= P[j];
    }
    t[k].resize(n + m - 1);
    for (int i = 0; i < n + m - 1; i++) {
      uint64_t sum = x[i].val() * coef[k];
      for (int j = 0; j < k; j++) sum += t[j][i] * coef[j];
      t[k][i] = sum % P[k];
      c[i] += T(t[k][i]) * weight;
    }
    weight *= T(P[k]);
  };
  [&]<int... k>(std::integer_sequence<int, k...>) {
    (digit(std::integral_constant<int, k>()), ...);
  }(std::make_integer_sequence<int, K>());
  return c;
}
