#define PROBLEM "https://judge.yosupo.jp/problem/double_ended_priority_queue"

#include "snippets/data_structure/interval_heap.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  IntervalHeap<int> heap;
  heap.data.reserve(n + q);
  for (int i = 0; i < n; i++) {
    int x;
    in >> x;
    heap.push(x);
  }
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t == 0) {
      int x;
      in >> x;
      heap.push(x);
    } else if (t == 1) {
      out << heap.pop_min() << '\n';
    } else {
      out << heap.pop_max() << '\n';
    }
  }
}
