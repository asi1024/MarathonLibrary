#define PROBLEM "https://judge.yosupo.jp/problem/lyndon_factorization"

#include <string>
#include <vector>

#include "snippets/string/lyndon_factorization.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  std::string s;
  in >> s;
  const std::vector<int> a = LyndonFactorization(s);
  const int k = a.size();
  for (int i = 0; i < k; i++) out << a[i] << (i + 1 < k ? ' ' : '\n');
}
