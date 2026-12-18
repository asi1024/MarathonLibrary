#define PROBLEM "https://judge.yosupo.jp/problem/number_of_substrings"

#include <cstdint>
#include <string>
#include <vector>

#include <atcoder/string>

#include "verify/common/fast_io.h"

// n (n + 1) / 2 substrings, less those that the suffix next in the suffix array also starts with.
int main() {
  FastInput in;
  FastOutput out;
  std::string s;
  in >> s;
  const int64_t n = s.size();
  int64_t ans = n * (n + 1) / 2;
  for (const int x : atcoder::lcp_array(s, atcoder::suffix_array(s))) ans -= x;
  out << ans << '\n';
}
