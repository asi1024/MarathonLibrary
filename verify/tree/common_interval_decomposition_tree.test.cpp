#define PROBLEM "https://judge.yosupo.jp/problem/common_interval_decomposition_tree"

#include <vector>

#include "snippets/tree/permutation_tree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<int> p(n);
  for (int& x : p) in >> x;
  const PermutationTree tree(p);
  out << tree.parent.size() << '\n';
  for (int k = 0; k < (int)tree.parent.size(); k++) {
    out << tree.parent[k] << ' ' << tree.left[k] << ' ' << tree.right[k] - 1 << ' '
        << (tree.linear[k] ? "linear\n" : "prime\n");
  }
}
