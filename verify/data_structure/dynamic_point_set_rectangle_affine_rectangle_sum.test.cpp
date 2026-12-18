#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum"

#include <atcoder/modint>

#include <array>
#include <utility>
#include <vector>

#include "snippets/data_structure/kd_tree.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

// The points not added yet have size 0, so that affine maps keep their sum 0.
struct S {
  mint sum, size;
};

// x -> a x + b
struct F {
  mint a, b;
};

S op(S x, S y) { return {x.sum + y.sum, x.size + y.size}; }
S e() { return {0, 0}; }
S mapping(F f, S x) { return {f.a * x.sum + f.b * x.size, x.size}; }
// f after g
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<std::pair<int, int>> points(n);
  std::vector<S> values(n);
  for (int i = 0; i < n; i++) {
    int w;
    in >> points[i].first >> points[i].second >> w;
    values[i] = {mint::raw(w), 1};
  }
  std::vector<std::array<int, 7>> queries(q);
  for (auto& query : queries) {
    in >> query[0];
    const int fields = query[0] == 0 ? 3 : query[0] == 1 ? 2 : query[0] == 2 ? 4 : 6;
    for (int j = 1; j <= fields; j++) in >> query[j];
    if (query[0] == 0) {
      points.push_back({query[1], query[2]});
      values.push_back(e());
    }
  }
  KDTree<S, op, e, F, mapping, composition, id> tree(points, values);
  int added = n;
  for (const auto& [t, a, b, c, d, f, g] : queries) {
    if (t == 0) {
      tree.Set(added++, {mint::raw(c), 1});
    } else if (t == 1) {
      tree.Set(a, {mint::raw(b), 1});
    } else if (t == 2) {
      out << tree.Prod(a, b, c, d).sum.val() << '\n';
    } else {
      tree.Apply(a, b, c, d, {mint::raw(f), mint::raw(g)});
    }
  }
}
