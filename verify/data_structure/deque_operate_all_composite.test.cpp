#define PROBLEM "https://judge.yosupo.jp/problem/deque_operate_all_composite"

#include <atcoder/modint>

#include "snippets/data_structure/foldable_deque.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// x -> a x + b
struct S {
  mint a, b;
};

// f, then g
S op(S f, S g) { return {f.a * g.a, f.b * g.a + g.b}; }
S e() { return {1, 0}; }

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  FoldableDeque<S, op, e> deque;
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t <= 1) {
      unsigned a, b;
      in >> a >> b;
      if (t == 0) {
        deque.push_front({mint::raw(a), mint::raw(b)});
      } else {
        deque.push_back({mint::raw(a), mint::raw(b)});
      }
    } else if (t == 2) {
      deque.pop_front();
    } else if (t == 3) {
      deque.pop_back();
    } else {
      unsigned x;
      in >> x;
      const S f = deque.AllProd();
      out << (f.a * mint::raw(x) + f.b).val() << '\n';
    }
  }
}
