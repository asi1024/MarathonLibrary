#define PROBLEM "https://judge.yosupo.jp/problem/range_parallel_unionfind"

#include <vector>

#include <atcoder/modint>

#include "snippets/data_structure/range_parallel_union_find.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<mint> sum(n);  // the sum of x over the set, at its root
  for (int i = 0; i < n; i++) {
    int x;
    in >> x;
    sum[i] = x;
  }
  RangeParallelUnionFind uf(n);
  mint answer = 0;
  for (int i = 0; i < q; i++) {
    int k, a, b;
    in >> k >> a >> b;
    uf.Unite(a, b, k, [&](int root, int child) {
      answer += sum[root] * sum[child];
      sum[root] += sum[child];
    });
    out << answer.val() << '\n';
  }
}
