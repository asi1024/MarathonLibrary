#define PROBLEM "https://judge.yosupo.jp/problem/suffixarray"

#include <string>
#include <vector>

#include <atcoder/string>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  std::string s;
  in >> s;
  const std::vector<int> sa = atcoder::suffix_array(s);
  const int n = sa.size();
  for (int i = 0; i < n; i++) out << sa[i] << (i + 1 < n ? ' ' : '\n');
}
