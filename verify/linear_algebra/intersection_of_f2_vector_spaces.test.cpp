#define PROBLEM "https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces"

#include <cstdint>
#include <vector>

#include "snippets/linear_algebra/f2_subspace.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  std::vector<uint64_t> u, v;
  while (t--) {
    int n, m;
    in >> n;
    u.resize(n);
    for (uint64_t& x : u) in >> x;
    in >> m;
    v.resize(m);
    for (uint64_t& y : v) in >> y;
    const std::vector<uint64_t> w = SubspaceIntersection(u, v);
    out << w.size();
    for (uint64_t z : w) out << ' ' << z;
    out << '\n';
  }
}
