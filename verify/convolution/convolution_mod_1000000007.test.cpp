#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod_1000000007"

#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/convolution_arbitrary_mod.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint1000000007;

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  auto read = [&](int size) {
    std::vector<mint> v(size);
    for (auto& x : v) {
      int value;
      in >> value;
      x = mint::raw(value);
    }
    return v;
  };
  const auto a = read(n), b = read(m);
  const auto c = ConvolutionArbitraryMod(a, b);
  for (int i = 0; i < n + m - 1; i++) out << c[i].val() << (i + 2 == n + m ? '\n' : ' ');
}
