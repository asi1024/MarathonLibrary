#define PROBLEM "https://judge.yosupo.jp/problem/chromatic_number"

#include <cstdint>
#include <vector>

#include "snippets/graph/chromatic_number.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<uint32_t> adj(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    in >> u >> v;
    adj[u] |= 1u << v;
    adj[v] |= 1u << u;
  }
  out << ChromaticNumber(adj) << '\n';
}
