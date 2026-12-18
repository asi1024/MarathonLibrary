#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n"

#include <cstdint>

#include "snippets/enumerative_combinatorics/stirling_mod_small_prime.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t, p;
  in >> t >> p;
  const StirlingModSmallPrime st(p);
  while (t--) {
    uint64_t n, k;
    in >> n >> k;
    out << st.Second(n, k) << '\n';
  }
}
