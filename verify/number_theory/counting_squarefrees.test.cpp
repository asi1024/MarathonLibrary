#define PROBLEM "https://judge.yosupo.jp/problem/counting_squarefrees"

#include <cstdint>

#include "snippets/number_theory/count_squarefree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  uint64_t n;
  in >> n;
  out << CountSquarefree(n) << '\n';
}
