#define PROBLEM "https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest"

#include <cstdint>
#include <vector>

#include "snippets/tree/link_cut_tree.h"
#include "verify/common/fast_io.h"

uint64_t Max(uint64_t a, uint64_t b) { return a > b ? a : b; }
uint64_t Zero() { return 0; }

// Edge i is the vertex n + i of the forest, with the value w_i * 2^20 + i; a path max of 0 means
// that the endpoints are not connected.
int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<int> u(m), v(m);
  std::vector<uint64_t> key(n + m, 0);
  for (int i = 0; i < m; i++) {
    uint64_t w;
    in >> u[i] >> v[i] >> w;
    key[n + i] = w << 20 | i;
  }
  LinkCutTree<uint64_t, Max, Zero> lct(key);
  for (int i = 0; i < m; i++) {
    int removed = i;
    if (u[i] != v[i]) {
      const uint64_t max = lct.Prod(u[i], v[i]);
      if (max == 0 || max > key[n + i]) {
        removed = -1;
        if (max != 0) {
          removed = max & ((1 << 20) - 1);
          lct.Cut(u[removed], n + removed);
          lct.Cut(v[removed], n + removed);
        }
        lct.Link(n + i, u[i]);
        lct.Link(v[i], n + i);
      }
    }
    out << removed << (i + 1 < m ? ' ' : '\n');
  }
}
