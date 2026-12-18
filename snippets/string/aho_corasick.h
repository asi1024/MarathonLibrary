#pragma once

#include <array>
#include <string_view>
#include <vector>


// Aho-Corasick automaton of patterns over the characters [BASE, BASE + SIGMA). Add each pattern to
// the trie, whose nodes are the prefixes, numbered as Add creates them (0: the empty string), then
// Build makes, in O(SIGMA) per node, link[v]: the node of the longest proper suffix of v, and
// next[v][c]: that of the longest suffix of v + c (the goto table).
template <int SIGMA = 26, char BASE = 'a'>
class AhoCorasick {
public:
  std::vector<std::array<int, SIGMA>> next = {{}};  // before Build, the children (0 for none)
  std::vector<int> link, order;                     // order: the nodes by depth, from the root

  // The node of s, made with its prefixes if new.
  int Add(std::string_view s) {
    int v = 0;
    for (const char ch : s) {
      const int c = ch - BASE;
      if (next[v][c] == 0) {
        next[v][c] = next.size();
        next.emplace_back();
      }
      v = next[v][c];
    }
    return v;
  }

  // By depth, since the row of link[v], shallower, is then complete: a child u of v gets the
  // link next[link[v]][c], a missing one its goto. The rows read are scattered: those 16 nodes
  // ahead are prefetched.
  void Build() {
    link.assign(next.size(), 0);
    order.assign(1, 0);
    order.reserve(next.size());
    for (const int u : next[0]) {
      if (u) order.push_back(u);
    }
    for (size_t k = 1; k < order.size(); k++) {
      if (k + 16 < order.size()) {
        const int w = order[k + 16];
        __builtin_prefetch(&next[w][0]), __builtin_prefetch(&next[w][SIGMA - 1]);
        __builtin_prefetch(&next[link[w]][0]), __builtin_prefetch(&next[link[w]][SIGMA - 1]);
      }
      const int v = order[k];
      const std::array<int, SIGMA>& fallback = next[link[v]];
      for (int c = 0; c < SIGMA; c++) {
        int& u = next[v][c];
        if (u) {
          link[u] = fallback[c];
          order.push_back(u);
        } else {
          u = fallback[c];
        }
      }
    }
  }

  // After Build, result[v]: the number of occurrences in text of the nonempty string of node v, the
  // pattern s for v = Add(s).
  std::vector<int> Occurrences(std::string_view text) const {
    std::vector<int> result(next.size());  // first, how often v is the longest suffix in the trie
    int v = 0;
    for (const char ch : text) {
      v = next[v][ch - BASE];
      result[v]++;
    }
    for (int k = order.size() - 1; k > 0; k--) result[link[order[k]]] += result[order[k]];
    return result;
  }
};
