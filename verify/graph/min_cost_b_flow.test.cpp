#define PROBLEM "https://judge.yosupo.jp/problem/min_cost_b_flow"

#include <algorithm>
#include <string>
#include <vector>

#include "snippets/graph/min_cost_b_flow.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<long long> b(n), cost(m);
  for (auto& x : b) in >> x;
  MinCostBFlow<long long, long long> flow(b);
  for (int i = 0; i < m; i++) {
    int s, t;
    long long l, u;
    in >> s >> t >> l >> u >> cost[i];
    flow.AddEdge(s, t, l, u, cost[i]);
  }
  if (!flow.Solve()) {
    out << "infeasible\n";
    return 0;
  }
  __int128 z = 0;  // up to m U C, beyond 64 bits
  for (int i = 0; i < m; i++) z += (__int128)cost[i] * flow.GetFlow(i);
  std::string digits;
  for (__int128 x = z < 0 ? -z : z; digits.empty() || x > 0; x /= 10) digits += char('0' + x % 10);
  if (z < 0) digits += '-';
  std::reverse(digits.begin(), digits.end());
  out << digits << '\n';
  for (const long long p : flow.BoundedPotential()) out << p << '\n';
  for (int i = 0; i < m; i++) out << flow.GetFlow(i) << '\n';
}
