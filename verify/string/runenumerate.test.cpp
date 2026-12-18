#define PROBLEM "https://judge.yosupo.jp/problem/runenumerate"

#include <string>

#include "snippets/string/runs.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  std::string s;
  in >> s;
  const auto runs = Runs(s);
  out << runs.size() << '\n';
  for (const auto& [t, l, r] : runs) out << t << ' ' << l << ' ' << r << '\n';
}
