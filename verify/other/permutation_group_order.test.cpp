#define PROBLEM "https://judge.yosupo.jp/problem/permutation_group_order"

#include <vector>

#include <atcoder/modint>

#include "snippets/other/schreier_sims.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, k;
  in >> n >> k;
  SchreierSims group(n);
  std::vector<int> p(n);
  for (int i = 0; i < k; i++) {
    for (int& x : p) in >> x;
    group.Insert(p);
  }
  out << group.Order<atcoder::modint998244353>().val() << '\n';
}
