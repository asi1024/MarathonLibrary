#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod_large"

#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/convolution_large.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  std::vector<mint> a, b;
  {
    FastInput in;  // up to 340 MB of text, freed before the convolution
    int n, m;
    in >> n >> m;
    a.resize(n);
    b.resize(m);
    for (auto* v : {&a, &b}) {
      for (auto& x : *v) {
        int value;
        in >> value;
        x = mint::raw(value);
      }
    }
  }
  const auto c = ConvolutionLarge(std::move(a), std::move(b));
  FastOutput out;
  const int len = c.size();
  for (int i = 0; i < len; i++) out << c[i].val() << (i + 1 == len ? '\n' : ' ');
}
