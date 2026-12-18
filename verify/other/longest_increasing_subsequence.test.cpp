#define PROBLEM "https://judge.yosupo.jp/problem/longest_increasing_subsequence"

#include <vector>

#include "snippets/other/longest_increasing_subsequence.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  std::vector<int> a(n);
  for (int& x : a) in >> x;
  const std::vector<int> lis = LongestIncreasingSubsequence(a);
  out << lis.size() << '\n';
  for (size_t i = 0; i < lis.size(); i++) out << lis[i] << (i + 1 < lis.size() ? ' ' : '\n');
}
