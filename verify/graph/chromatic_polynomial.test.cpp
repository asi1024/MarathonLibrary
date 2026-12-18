#define PROBLEM "https://judge.yosupo.jp/problem/chromatic_polynomial"

#include <cstdint>
#include <vector>

#include "snippets/graph/chromatic_polynomial.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<uint32_t> adj(n);
  bool loop = false;
  for (int i = 0; i < m; i++) {
    int u, v;
    in >> u >> v;
    loop |= u == v;
    adj[u] |= 1u << v;
    adj[v] |= 1u << u;
  }
  // A loop leaves no colouring.
  std::vector<atcoder::modint998244353> p(n + 1);
  if (!loop) p = ChromaticPolynomial(adj);
  for (int i = 0; i <= n; i++) out << p[i].val() << (i == n ? '\n' : ' ');
}
