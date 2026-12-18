#define PROBLEM "https://judge.yosupo.jp/problem/wildcard_pattern_matching"

#include <string>
#include <vector>

#include "snippets/string/wildcard_matching.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  std::string s, t;
  in >> s >> t;
  const std::vector<bool> w = WildcardMatching(s, t);
  std::string line(w.size(), '0');
  for (size_t i = 0; i < w.size(); i++) line[i] += w[i];
  out << line << '\n';
}
