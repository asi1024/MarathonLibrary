#define PROBLEM "https://judge.yosupo.jp/problem/stern_brocot_tree"

#include <string>

#include "snippets/number_theory/stern_brocot.h"
#include "verify/common/fast_io.h"

int main() {
  FastInput in;
  FastOutput out;
  int t;
  in >> t;
  std::string type;
  for (int i = 0; i < t; i++) {
    in >> type;
    if (type == "ENCODE_PATH") {
      long long a, b;
      in >> a >> b;
      const auto path = SternBrocotPath(a, b);
      out << path.size();
      for (const auto& [c, k] : path) out << ' ' << c << ' ' << k;
      out << '\n';
    } else if (type == "DECODE_PATH") {
      int k;
      in >> k;
      SternBrocotNode node;
      for (int j = 0; j < k; j++) {
        char c;
        long long n;
        in >> c >> n;
        node.Move(c, n);
      }
      out << node.P() << ' ' << node.Q() << '\n';
    } else if (type == "LCA") {
      long long a, b, c, d;
      in >> a >> b >> c >> d;
      const SternBrocotNode node = SternBrocotLca(a, b, c, d);
      out << node.P() << ' ' << node.Q() << '\n';
    } else if (type == "ANCESTOR") {
      long long k, a, b;
      in >> k >> a >> b;
      const SternBrocotNode node = SternBrocotDescend(a, b, k);
      if (node.depth < k) {
        out << "-1\n";
      } else {
        out << node.P() << ' ' << node.Q() << '\n';
      }
    } else {  // RANGE
      long long a, b;
      in >> a >> b;
      const SternBrocotNode node = SternBrocotDescend(a, b);
      out << node.lp << ' ' << node.lq << ' ' << node.rp << ' ' << node.rq << '\n';
    }
  }
}
