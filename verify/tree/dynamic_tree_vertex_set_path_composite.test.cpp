#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite"

#include <vector>

#include <atcoder/modint>

#include "snippets/tree/link_cut_tree.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// x -> a x + b
struct F {
  mint a, b;
};

// f, then g
F Compose(F f, F g) { return {g.a * f.a, g.a * f.b + g.b}; }
F Id() { return {1, 0}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<F> f(n);
  for (auto& [a, b] : f) {
    unsigned c, d;
    in >> c >> d;
    a = mint::raw(c);
    b = mint::raw(d);
  }
  LinkCutTree<F, Compose, Id> lct(f);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    in >> u >> v;
    lct.Link(u, v);
  }
  for (int i = 0; i < q; i++) {
    int t;
    in >> t;
    if (t == 0) {
      int u, v, w, x;
      in >> u >> v >> w >> x;
      lct.Cut(u, v);
      lct.Link(w, x);
    } else if (t == 1) {
      int p;
      unsigned c, d;
      in >> p >> c >> d;
      lct.Set(p, {mint::raw(c), mint::raw(d)});
    } else {
      int u, v;
      unsigned x;
      in >> u >> v >> x;
      const F g = lct.Prod(u, v);
      out << (g.a * mint::raw(x) + g.b).val() << '\n';
    }
  }
}
