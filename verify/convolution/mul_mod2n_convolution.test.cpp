#define PROBLEM "https://judge.yosupo.jp/problem/mul_mod2n_convolution"

#include <cstdint>
#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/multiplicative_convolution.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  const int size = 1 << n;
  std::vector<mint> a(size), b(size);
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
  const auto c = MulMod2nConvolution(a, b);
  for (int i = 0; i < size; i++) out << c[i].val() << (i + 1 < size ? ' ' : '\n');
}
