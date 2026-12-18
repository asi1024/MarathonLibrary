#define PROBLEM "https://judge.yosupo.jp/problem/segment_add_get_min"

#include <vector>

#include "snippets/data_structure/li_chao_tree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<long long> l(n + q), r(n + q), a(n + q), b(n + q), xs;
  std::vector<int> type(n + q, 0);
  for (int i = 0; i < n; i++) in >> l[i] >> r[i] >> a[i] >> b[i];
  for (int i = n; i < n + q; i++) {
    in >> type[i];
    if (type[i] == 0) {
      in >> l[i] >> r[i] >> a[i] >> b[i];
    } else {
      in >> l[i];
      xs.push_back(l[i]);
    }
  }
  LiChaoTree<long long> tree(xs);
  for (int i = 0; i < n + q; i++) {
    if (type[i] == 0) {
      tree.AddSegment(l[i], r[i], a[i], b[i]);
    } else {
      const long long y = tree.Get(l[i]);
      if (y == tree.INF) {
        out << "INFINITY\n";
      } else {
        out << y << '\n';
      }
    }
  }
}
