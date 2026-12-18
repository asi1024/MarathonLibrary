#define PROBLEM "https://judge.yosupo.jp/problem/convolution_F_2_64"

#include <cstdint>
#include <utility>
#include <vector>

#include "snippets/convolution/convolution_f2_64.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n, m;
  in >> n >> m;
  std::vector<uint64_t> a(n), b(m);
  for (uint64_t& x : a) in >> x;
  for (uint64_t& x : b) in >> x;
  const std::vector<uint64_t> c = ConvolutionF2_64(std::move(a), std::move(b));
  for (int i = 0; i < n + m - 1; i++) out << c[i] << (i + 2 < n + m ? ' ' : '\n');
}
