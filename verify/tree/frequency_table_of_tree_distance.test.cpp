#define PROBLEM "https://judge.yosupo.jp/problem/frequency_table_of_tree_distance"

#include <algorithm>
#include <utility>
#include <vector>

#include <atcoder/convolution>

#include "snippets/graph/csr_graph.h"
#include "snippets/tree/centroid_decomposition.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<std::pair<int, int>> edges;
  for (int i = 0; i < n - 1; i++) {
    int a, b;
    in >> a >> b;
    edges.push_back({a, b});
    edges.push_back({b, a});
  }
  const CentroidDecomposition cd(CsrGraph<int>(n, edges));
  // The number of vertices of the component of c at each distance from c (inner[c]) and from
  // parent[c] (outer[c]). inner[c]^2 counts the ordered pairs by the length of their walk through
  // c, outer[c]^2 those of them on the same side, whose walk is not their path.
  std::vector<std::vector<long long>> inner(n), outer(n);
  auto count = [](std::vector<long long>& h, int d) {
    if ((int)h.size() <= d) h.resize(d + 1);
    h[d]++;
  };
  for (int v = 0; v < n; v++) {
    const auto a = cd.Ancestors(v);
    for (int k = 0; k < (int)a.size(); k++) {
      count(inner[a[k].first], a[k].second);
      if (k > 0) count(outer[a[k].first], a[k - 1].second);
    }
  }
  // h * h by one NTT prime when its terms, at most max(h) * sum(h), are below it, else by three.
  auto square = [](const std::vector<long long>& h) {
    long long max = 0, sum = 0;
    for (const long long y : h) max = std::max(max, y), sum += y;
    if (max * sum < 998244353) return atcoder::convolution<998244353>(h, h);
    return atcoder::convolution_ll(h, h);
  };
  std::vector<long long> x(2 * n);
  for (int c = 0; c < n; c++) {
    const std::vector<long long> plus = square(inner[c]), minus = square(outer[c]);
    for (int i = 0; i < (int)plus.size(); i++) x[i] += plus[i];
    for (int i = 0; i < (int)minus.size(); i++) x[i] -= minus[i];
  }
  for (int i = 1; i < n; i++) out << x[i] / 2 << (i + 1 < n ? ' ' : '\n');
}
