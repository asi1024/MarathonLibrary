#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_sort_range_composite"

#include <algorithm>
#include <vector>

#include <atcoder/modint>

#include "snippets/data_structure/sortable_segment_tree.h"
#include "verify/common/fast_io.h"

using mint = atcoder::modint998244353;

struct Affine {
  mint a, b;
};
Affine op(Affine f, Affine g) { return {f.a * g.a, f.b * g.a + g.b}; }
Affine e() { return {1, 0}; }

int main() {
  FastInput in;
  FastOutput out;
  int n, q;
  in >> n >> q;
  std::vector<int> p(n), qt(q), qi(q), qj(q), qp(q), qa(q), qb(q);
  std::vector<Affine> values(n);
  for (int i = 0; i < n; i++) {
    int a, b;
    in >> p[i] >> a >> b;
    values[i] = {a, b};
  }
  // Keys: the ranks of all the p, given in the initial values and the updates.
  std::vector<int> all(p);
  for (int t = 0; t < q; t++) {
    in >> qt[t] >> qi[t] >> qj[t];
    if (qt[t] == 0) {
      qp[t] = qj[t];
      in >> qa[t] >> qb[t];
      all.push_back(qp[t]);
    } else if (qt[t] == 1) {
      in >> qa[t];
    }
  }
  std::sort(all.begin(), all.end());
  auto rank = [&](int x) { return int(std::lower_bound(all.begin(), all.end(), x) - all.begin()); };
  for (int& x : p) x = rank(x);
  SortableSegmentTree<Affine, op, e> seq(all.size(), p, values);
  for (int t = 0; t < q; t++) {
    if (qt[t] == 0) {
      seq.Set(qi[t], rank(qp[t]), {qa[t], qb[t]});
    } else if (qt[t] == 1) {
      const Affine f = seq.Prod(qi[t], qj[t]);
      out << (f.a * qa[t] + f.b).val() << '\n';
    } else {
      seq.Sort(qi[t], qj[t], qt[t] == 3);
    }
  }
}
