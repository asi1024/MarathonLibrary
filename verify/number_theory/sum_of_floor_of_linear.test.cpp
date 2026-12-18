#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_floor_of_linear"

#include <atcoder/math>

#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  for (int i = 0; i < t; i++) {
    long long n, m, a, b;
    in >> n >> m >> a >> b;
    out << atcoder::floor_sum(n, m, a, b) << '\n';
  }
}
