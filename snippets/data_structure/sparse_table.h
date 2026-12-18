#pragma once

#include <bit>
#include <cassert>
#include <utility>
#include <vector>


// Range products in O(1) for an idempotent op (op(x, x) == x), such as min, max, gcd, and, or.
//
// Example: range min.
//
//   using S = int;
//   S op(S x, S y) { return std::min(x, y); }
//   S e() { return INT_MAX; }
//
//   SparseTable<S, op, e> t(a);  // std::vector<S> a
//   int min = t.Prod(l, r);      // min of a[l], ..., a[r - 1]

template <class S, S (*op)(S, S), S (*e)()>
class SparseTable {
public:
  std::vector<std::vector<S>> table;  // table[k][i]: op over [i, i + 2^k)

  SparseTable(const std::vector<S>& v) : table{v} {
    const int n = v.size();
    for (int k = 1; (1 << k) <= n; k++) {
      const std::vector<S>& prev = table.back();
      std::vector<S> next(n - (1 << k) + 1);
      for (int i = 0; i < (int)next.size(); i++) next[i] = op(prev[i], prev[i + (1 << (k - 1))]);
      table.push_back(std::move(next));
    }
  }

  inline S Prod(int l, int r) const {
    assert(0 <= l && l <= r && r <= (int)table[0].size());
    if (l == r) return e();
    const int k = std::bit_width(unsigned(r - l)) - 1;
    return op(table[k][l], table[k][r - (1 << k)]);
  }
};
