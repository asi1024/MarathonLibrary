#define PROBLEM "https://judge.yosupo.jp/problem/min_plus_convolution_concave_arbitrary"

#include <vector>

#include "snippets/convolution/min_plus_convolution.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<long long> a(n), b(m);
  for (long long& x : a) in >> x;
  for (long long& x : b) in >> x;
  const std::vector<long long> c = MinPlusConvolutionConcaveArbitrary(a, b);
  for (int k = 0; k < n + m - 1; k++) out << c[k] << (k + 1 < n + m - 1 ? ' ' : '\n');
}
