#define PROBLEM "https://judge.yosupo.jp/problem/mul_modp_convolution"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/multiplicative_convolution.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int p;
  in >> p;
  std::vector<mint> a(p), b(p);
  for (auto& x : a) {
    uint32_t v;
    in >> v;
    x = mint::raw(v);
  }
  for (auto& x : b) {
    uint32_t v;
    in >> v;
    x = mint::raw(v);
  }
  const auto c = MulModPConvolution(a, b);
  for (int i = 0; i < p; i++) out << c[i].val() << (i + 1 < p ? ' ' : '\n');
}
