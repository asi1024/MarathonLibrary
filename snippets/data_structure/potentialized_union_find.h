#pragma once

#include <utility>
#include <vector>


// Union-find over unknowns a[x] in a group (S, op, e, inv), which need not be commutative.
//
// Example: differences of integers.
//
//   using S = long long;
//   S op(S x, S y) { return x + y; }
//   S e() { return 0; }
//   S inv(S x) { return -x; }
//
//   PotentializedUnionFind<S, op, e, inv> uf(n);
//   bool ok = uf.Unite(x, y, w);  // a[x] = a[y] + w; false if it contradicts
//   S d = uf.Diff(x, y);          // a[x] - a[y], only if uf.Same(x, y)
//
// Example: a[x] = c * a[y] + w for c != 0. Here Unite also returns false for a relation that leaves
// a single solution, as a[x] = 2 * a[x] + 1 does.
//
//   using mint = atcoder::modint998244353;
//   struct S { mint c, w; bool operator==(const S&) const = default; };  // t -> c * t + w
//   S op(S f, S g) { return {g.c * f.c, g.c * f.w + g.w}; }  // f, then g
//   S e() { return {1, 0}; }
//   S inv(S f) { return {f.c.inv(), -f.w / f.c}; }
//
//   PotentializedUnionFind<S, op, e, inv> uf(n);
//   bool ok = uf.Unite(x, y, {c, w});  // a[x] = c * a[y] + w
//   S d = uf.Diff(x, y);               // a[x] = d.c * a[y] + d.w, only if uf.Same(x, y)

template <class S, S (*op)(S, S), S (*e)(), S (*inv)(S)>
class PotentializedUnionFind {
public:
  std::vector<int> data;
  std::vector<S> potential;  // a[parent]^-1 a[x]

  PotentializedUnionFind(int n) : data(n, -1), potential(n, e()) {}

  int Find(int x) {
    if (data[x] < 0) return x;
    const int root = Find(data[x]);
    potential[x] = op(potential[data[x]], potential[x]);
    return data[x] = root;
  }

  inline int Size(int x) { return -data[Find(x)]; }
  inline bool Same(int x, int y) { return Find(x) == Find(y); }

  // a[Find(x)]^-1 a[x].
  inline S Potential(int x) { Find(x); return potential[x]; }

  // a[y]^-1 a[x], for x and y in the same set.
  inline S Diff(int x, int y) { return op(inv(Potential(y)), Potential(x)); }

  // Adds a[x] = a[y] w; returns false, changing nothing, if it contradicts what is known.
  bool Unite(int x, int y, S w) {
    int rx = Find(x), ry = Find(y);
    w = op(op(potential[y], w), inv(potential[x]));  // a[ry]^-1 a[rx]
    if (rx == ry) return w == e();
    if (data[rx] < data[ry]) {
      std::swap(rx, ry);
      w = inv(w);
    }
    data[ry] += data[rx];
    data[rx] = ry;
    potential[rx] = w;
    return true;
  }
};
