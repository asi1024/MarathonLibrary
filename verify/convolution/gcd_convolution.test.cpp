#define PROBLEM "https://judge.yosupo.jp/problem/gcd_convolution"

#include <cstdint>
#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/convolution/divisor_transform.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<mint> a(n + 1), b(n + 1);  // index 0 unused
  for (int i = 1; i <= n; i++) {
    uint32_t v;
    in >> v;
    a[i] = mint::raw(v);
  }
  for (int i = 1; i <= n; i++) {
    uint32_t v;
    in >> v;
    b[i] = mint::raw(v);
  }
  const auto c = GcdConvolution(std::move(a), std::move(b));
  for (int i = 1; i <= n; i++) out << c[i].val() << (i < n ? ' ' : '\n');
}
