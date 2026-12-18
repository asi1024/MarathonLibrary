#define PROBLEM "https://judge.yosupo.jp/problem/zalgorithm"

#include <string>
#include <vector>

#include <atcoder/string>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  std::string s;
  in >> s;
  const std::vector<int> z = atcoder::z_algorithm(s);
  const int n = z.size();
  for (int i = 0; i < n; i++) out << z[i] << (i + 1 < n ? ' ' : '\n');
}
