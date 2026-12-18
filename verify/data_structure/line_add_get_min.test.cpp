#define PROBLEM "https://judge.yosupo.jp/problem/line_add_get_min"

#include <vector>

#include "snippets/data_structure/li_chao_tree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> a(n + q), b(n + q), xs;
  std::vector<int> type(n + q, 0);
  for (int i = 0; i < n; i++) in >> a[i] >> b[i];
  for (int i = n; i < n + q; i++) {
    in >> type[i] >> a[i];
    if (type[i] == 0) {
      in >> b[i];
    } else {
      xs.push_back(a[i]);
    }
  }
  LiChaoTree<long long> tree(xs);
  for (int i = 0; i < n + q; i++) {
    if (type[i] == 0) {
      tree.AddLine(a[i], b[i]);
    } else {
      out << tree.Get(a[i]) << '\n';
    }
  }
}
