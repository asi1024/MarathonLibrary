#define PROBLEM "https://judge.yosupo.jp/problem/persistent_unionfind"

#include <vector>

#include "snippets/data_structure/rollback_union_find.h"
#include "verify/common/fast_io.h"

// Offline: a depth-first search over the tree of versions, undoing each edge on the way back.
int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> t(q), u(q), v(q), head(q + 1, -1), next(q);
  for (int i = 0; i < q; i++) {
    int k;
    in >> t[i] >> k >> u[i] >> v[i];
    next[i] = head[k + 1];  // query i comes after version k, the version of query k
    head[k + 1] = i;
  }
  RollbackUnionFind uf(n);
  std::vector<bool> answers(q), united(q);
  std::vector<int> stack;
  for (int i = head[0]; i >= 0; i = next[i]) stack.push_back(i);
  while (!stack.empty()) {
    const int i = stack.back();
    stack.pop_back();
    if (i < 0) {
      if (united[~i]) uf.Undo();
    } else if (t[i] == 1) {
      answers[i] = uf.Same(u[i], v[i]);
    } else {
      united[i] = uf.Unite(u[i], v[i]);
      stack.push_back(~i);
      for (int j = head[i + 1]; j >= 0; j = next[j]) stack.push_back(j);
    }
  }
  for (int i = 0; i < q; i++) {
    if (t[i] == 1) out << bool(answers[i]) << '\n';
  }
}
