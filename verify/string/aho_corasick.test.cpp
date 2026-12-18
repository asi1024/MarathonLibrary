#define PROBLEM "https://judge.yosupo.jp/problem/aho_corasick"

#include <string>
#include <vector>

#include "snippets/string/aho_corasick.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int n;
  in >> n;
  AhoCorasick ac;
  std::vector<int> ends(n);
  std::string s;
  for (int& v : ends) {
    in >> s;
    v = ac.Add(s);
  }
  const int size = ac.next.size();
  std::vector<int> parent(size);  // from the children before Build; parent[0] takes the 0s
  for (int v = 0; v < size; v++) {
    for (const int u : ac.next[v]) parent[u] = v;
  }
  ac.Build();
  out << size << '\n';
  for (int v = 1; v < size; v++) out << parent[v] << ' ' << ac.link[v] << '\n';
  for (int i = 0; i < n; i++) out << ends[i] << (i + 1 < n ? ' ' : '\n');
}
