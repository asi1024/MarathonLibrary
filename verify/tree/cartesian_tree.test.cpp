#define PROBLEM "https://judge.yosupo.jp/problem/cartesian_tree"

#include <vector>

#include "snippets/tree/cartesian_tree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<int> a(n);
  for (int& x : a) in >> x;
  const std::vector<int> parent = CartesianTree(a);
  for (int i = 0; i < n; i++) out << (parent[i] < 0 ? i : parent[i]) << (i + 1 < n ? ' ' : '\n');
}
