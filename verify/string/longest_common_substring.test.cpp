#define PROBLEM "https://judge.yosupo.jp/problem/longest_common_substring"

#include <string>
#include <vector>

#include <atcoder/string>

#include "verify/common/fast_io.h"

// In the suffix array of s + '$' + t, the longest common substring is the longest common prefix of
// two neighbours, one from s and one from t; '$' keeps the prefixes from crossing over.
int main() {
  FastInput in;
  FastOutput out;
  std::string s, t;
  in >> s >> t;
  const int n = s.size(), m = t.size();
  const std::string u = s + '$' + t;
  const std::vector<int> sa = atcoder::suffix_array(u);
  const std::vector<int> lcp = atcoder::lcp_array(u, sa);
  int len = 0, a = 0, c = 0;
  for (int i = 0; i + 1 < n + m + 1; i++) {
    if (lcp[i] <= len || (sa[i] < n) == (sa[i + 1] < n)) continue;
    len = lcp[i];
    a = sa[i] < n ? sa[i] : sa[i + 1];
    c = (sa[i] < n ? sa[i + 1] : sa[i]) - n - 1;
  }
  out << a << ' ' << a + len << ' ' << c << ' ' << c + len << '\n';
}
