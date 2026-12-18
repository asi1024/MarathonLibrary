#define PROBLEM "https://judge.yosupo.jp/problem/palindromes_in_deque"

#include "snippets/string/double_ended_eertree.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int q;
  in >> q;
  DoubleEndedEertree<26> tree(q);
  for (int i = 0; i < q; i++) {
    int type;
    in >> type;
    if (type <= 1) {
      char c;
      in >> c;
      type == 0 ? tree.push_front(c - 'a') : tree.push_back(c - 'a');
    } else {
      type == 2 ? tree.pop_front() : tree.pop_back();
    }
    out << tree.count << ' ' << tree.nodes[tree.Prefix()].len << ' '
        << tree.nodes[tree.Suffix()].len << '\n';
  }
}
