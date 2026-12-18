#define PROBLEM "https://judge.yosupo.jp/problem/persistent_queue"

#include "snippets/data_structure/persistent_queue.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  PersistentQueue<int> queue;  // version i + 1 is S_i
  for (int i = 0; i < q; i++) {
    int type, t;
    in >> type >> t;
    if (type == 0) {
      int x;
      in >> x;
      queue.push(t + 1, x);
    } else {
      out << queue.front(t + 1) << '\n';
      queue.pop(t + 1);
    }
  }
}
