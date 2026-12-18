#define PROBLEM "https://judge.yosupo.jp/problem/set_xor_min"

#include "snippets/data_structure/binary_trie.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  BinaryTrie<30> trie;
  for (int i = 0; i < q; i++) {
    int t, x;
    in >> t >> x;
    if (t == 0) {
      if (trie.count(x) == 0) trie.insert(x);
    } else if (t == 1) {
      if (trie.count(x) != 0) trie.erase(x);
    } else {
      out << trie.Kth(0, x) << '\n';
    }
  }
}
