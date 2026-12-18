#define PROBLEM "https://judge.yosupo.jp/problem/multipoint_evaluation"

#include <vector>

#include <atcoder/modint>

#include "snippets/polynomial/multipoint_evaluation.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<mint> f(n), p(m);
  for (mint& x : f) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  for (mint& x : p) {
    int v;
    in >> v;
    x = mint::raw(v);
  }
  const std::vector<mint> res = SubproductTree<mint>(p).Evaluate(f);
  for (int i = 0; i < m; i++) out << res[i].val() << (i + 1 < m ? ' ' : '\n');
}
