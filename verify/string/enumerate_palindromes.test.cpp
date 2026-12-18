#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_palindromes"

#include <string>
#include <vector>

#include "snippets/string/manacher.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  std::string s;
  in >> s;
  const std::vector<int> r = Manacher(s);
  for (size_t i = 0; i < r.size(); i++) out << r[i] << (i + 1 < r.size() ? ' ' : '\n');
}
