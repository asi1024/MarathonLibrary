#define PROBLEM "https://judge.yosupo.jp/problem/prefix_substring_lcs"

#include <array>
#include <string>
#include <vector>

#include "snippets/string/prefix_substring_lcs.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int q;
  std::string s, t;
  in >> q >> s >> t;
  std::vector<std::array<int, 3>> queries(q);
  for (auto& [a, b, c] : queries) in >> a >> b >> c;
  for (const int x : PrefixSubstringLcs(s, t, queries)) out << x << '\n';
}
