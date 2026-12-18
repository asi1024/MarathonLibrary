#pragma once

#include <vector>


// The Cartesian tree of a, minimum at the root, in O(n): parent[i], -1 at the root. i is the left
// child of parent[i] iff i < parent[i]. Of equal values the leftmost is the ancestor.
template <class T>
std::vector<int> CartesianTree(const std::vector<T>& a) {
  const int n = a.size();
  std::vector<int> parent(n, -1);
  for (int i = 1; i < n; i++) {
    // Climb the right spine from i - 1, the stack of the usual algorithm; the part above a[i]
    // becomes the left subtree of i.
    int j = i - 1, last = -1;
    while (j >= 0 && a[i] < a[j]) last = j, j = parent[j];
    parent[i] = j;
    if (last >= 0) parent[last] = i;
  }
  return parent;
}
