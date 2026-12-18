#define PROBLEM "https://judge.yosupo.jp/problem/multivariate_convolution_cyclic"

#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/multivariate_cyclic_convolution.h"
#include "verify/common/fast_io.h"

int main() {
  using mint = atcoder::modint;
  FastInput in;
  FastOutput out;
  int p, k;
  in >> p >> k;
  mint::set_mod(p);
  std::vector<int> n(k);
  int size = 1;
  for (int& x : n) {
    in >> x;
    size *= x;
  }
  std::vector<mint> f(size), g(size);
  for (int i = 0, v; i < 2 * size; i++) {
    in >> v;
    (i < size ? f[i] : g[i - size]) = mint::raw(v);
  }
  const auto h = MultivariateCyclicConvolution(n, f, g);
  for (int i = 0; i < size; i++) out << h[i].val() << (i + 1 < size ? ' ' : '\n');
}
