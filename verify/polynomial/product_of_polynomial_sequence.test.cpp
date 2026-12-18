#define PROBLEM "https://judge.yosupo.jp/problem/product_of_polynomial_sequence"

#include <utility>
#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/polynomial_product.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::vector<mint>> fs(n);
  for (std::vector<mint>& f : fs) {
    int d;
    in >> d;
    f.resize(d + 1);
    for (mint& x : f) {
      int v;
      in >> v;
      x = mint::raw(v);
    }
  }
  const std::vector<mint> f = PolynomialProduct(std::move(fs));
  for (size_t i = 0; i < f.size(); i++) out << f[i].val() << (i + 1 < f.size() ? ' ' : '\n');
}
