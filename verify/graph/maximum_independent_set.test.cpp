#define PROBLEM "https://judge.yosupo.jp/problem/maximum_independent_set"

#include <bit>
#include <cstdint>
#include <vector>

#include "snippets/graph/maximum_independent_set.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<uint64_t> adj(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    in >> u >> v;
    adj[u] |= 1ULL << v;
    adj[v] |= 1ULL << u;
  }
  const uint64_t set = MaximumIndependentSet(adj);
  out << std::popcount(set) << '\n';
  for (int v = 0; v < n; v++) {
    if (set >> v & 1) out << v << ' ';
  }
  out << '\n';
}
