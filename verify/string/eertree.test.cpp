#define PROBLEM "https://judge.yosupo.jp/problem/eertree"

#include <string>
#include <vector>

#include "snippets/string/eertree.h"
#include "verify/common/fast_io.h"

// The problem numbers the roots -1 and 0, one less than the snippet.
int main() {
  FastInput in;
  FastOutput out;
  std::string s;
  in >> s;
  const int n = s.size();
  Eertree<26> tree;
  std::vector<int> suffix(n);
  for (int i = 0; i < n; i++) suffix[i] = tree.push_back(s[i] - 'a');
  const int size = tree.len.size();
  out << size - 2 << '\n';
  for (int v = 2; v < size; v++) out << tree.parent[v] - 1 << ' ' << tree.link[v] - 1 << '\n';
  for (int i = 0; i < n; i++) out << suffix[i] - 1 << (i + 1 < n ? ' ' : '\n');
}
