#define PROBLEM "https://judge.yosupo.jp/problem/predecessor_problem"

#include <string>

#include "snippets/data_structure/fast_set.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  std::string t;
  in >> n >> q >> t;
  FastSet set(n);
  for (int i = 0; i < n; i++) {
    if (t[i] == '1') set.insert(i);
  }
  for (int i = 0; i < q; i++) {
    int c, k;
    in >> c >> k;
    if (c == 0) {
      set.insert(k);
    } else if (c == 1) {
      set.erase(k);
    } else if (c == 2) {
      out << set.contains(k) << '\n';
    } else if (c == 3) {
      out << set.next(k) << '\n';
    } else {
      out << set.prev(k) << '\n';
    }
  }
}
