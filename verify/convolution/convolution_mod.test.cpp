#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod"

#include <cstdint>
#include <vector>

#include <atcoder/convolution>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<uint32_t> a(n), b(m);
  for (auto& x : a) in >> x;
  for (auto& x : b) in >> x;
  const auto c = atcoder::convolution(a, b);
  for (int i = 0; i < n + m - 1; i++) out << c[i] << (i + 2 == n + m ? '\n' : ' ');
}
