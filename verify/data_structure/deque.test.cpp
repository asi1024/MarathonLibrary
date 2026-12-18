#define PROBLEM "https://judge.yosupo.jp/problem/deque"

#include "snippets/data_structure/deque.h"
#include "verify/common/fast_io.h"

// At most Q <= 500000 elements; static, to keep the array off the stack.
static Deque<int, 1 << 19> deque;

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t == 0) {
      int x;
      in >> x;
      deque.push_front(x);
    } else if (t == 1) {
      int x;
      in >> x;
      deque.push_back(x);
    } else if (t == 2) {
      deque.pop_front();
    } else if (t == 3) {
      deque.pop_back();
    } else {
      int k;
      in >> k;
      out << deque[k] << '\n';
    }
  }
}
