#pragma once

#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>


// A multiset of BITS-bit integers.
template <int BITS>
class BinaryTrie {
public:
  struct Node {
    std::array<int, 2> children;
    int count;
  };
  std::vector<Node> nodes = {{{0, 0}, 0}, {{0, 0}, 0}};  // nodes[0]: none, nodes[1]: the root

  inline int size() const { return nodes[1].count; }
  inline bool empty() const { return size() == 0; }

  inline int count(uint64_t x) const {
    assert(std::bit_width(x) <= BITS);
    int node = 1;
    for (int b = BITS - 1; b >= 0; b--) node = nodes[node].children[x >> b & 1];
    return nodes[node].count;
  }

  void insert(uint64_t x) {
    assert(std::bit_width(x) <= BITS);
    int node = 1;
    nodes[node].count++;
    for (int b = BITS - 1; b >= 0; b--) {
      const int bit = x >> b & 1;
      if (nodes[node].children[bit] == 0) {
        nodes[node].children[bit] = nodes.size();
        nodes.push_back({{0, 0}, 0});
      }
      node = nodes[node].children[bit];
      nodes[node].count++;
    }
  }

  // Removes one copy of x, which must be in the set.
  void erase(uint64_t x) {
    assert(count(x) > 0);
    int node = 1;
    nodes[node].count--;
    for (int b = BITS - 1; b >= 0; b--) {
      node = nodes[node].children[x >> b & 1];
      nodes[node].count--;
    }
  }

  // The k-th smallest (0-indexed) of v ^ x over the elements v, for 0 <= k < size(); the minimum
  // of v ^ x if k is 0.
  uint64_t Kth(int k, uint64_t x = 0) const {
    assert(0 <= k && k < size());
    int node = 1;
    uint64_t result = 0;
    for (int b = BITS - 1; b >= 0; b--) {
      const int bit = x >> b & 1;
      const int same = nodes[node].children[bit];
      if (k < nodes[same].count) {
        node = same;
      } else {
        k -= nodes[same].count;
        node = nodes[node].children[bit ^ 1];
        result |= uint64_t(1) << b;
      }
    }
    return result;
  }
};
