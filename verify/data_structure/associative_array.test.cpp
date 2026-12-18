#define PROBLEM "https://judge.yosupo.jp/problem/associative_array"

#include <cstdint>

#include "snippets/data_structure/hash_map.h"
#include "verify/common/fast_io.h"

// HashMap indexes by the low bits of the key, so the keys go through a bijection (the splitmix64
// finalizer) that spreads them, against keys made to collide. At most 10^6 keys in 2^21 slots
// keep the table under half full, and MAX_PROBE = SIZE never cuts a probe short: no evictions.
uint64_t Mix(uint64_t x) {
  x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
  x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
  return x ^ (x >> 31);
}

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  HashMap<uint64_t, 1 << 21, 1 << 21> map;
  for (int i = 0; i < q; i++) {
    int t;
    uint64_t k;
    in >> t >> k;
    if (t == 0) {
      uint64_t v;
      in >> v;
      map[Mix(k)] = v;
    } else {
      out << map[Mix(k)] << '\n';
    }
  }
}
