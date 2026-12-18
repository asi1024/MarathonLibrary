#pragma once

#include <array>
#include <cassert>
#include <vector>


// The eertree (palindromic tree) of a string over [0, SIGMA) built by push_back(c), e.g. with
// c = s[i] - 'a', in amortised O(1) per character. Node 0 is the root of length -1, node 1 the
// empty string, and nodes 2, 3, ... the distinct non-empty palindromes in the order in which they
// first occur.
template <int SIGMA = 26>
class Eertree {
public:
  std::vector<int> s;
  std::vector<int> len = {-1, 0}, link = {0, 0};  // link: the longest proper palindromic suffix
  std::vector<int> parent = {0, 0};  // parent[v]: str(v) without its two ends
  std::vector<std::array<int, SIGMA>> next = {{}, {}};  // next[v][c]: c str(v) c, or 0 if none
  int last = 1;  // the longest palindromic suffix of s

  // Appends c and returns the node of the longest palindromic suffix of s.
  int push_back(int c) {
    assert(0 <= c && c < SIGMA);
    const int i = s.size();
    s.push_back(c);
    // The longest palindromic suffix of str(v) (v itself included) preceded by c in s.
    auto find = [&](int v) {
      while (len[v] == i || s[i - len[v] - 1] != c) v = link[v];
      return v;
    };
    const int x = find(last);
    if (next[x][c] == 0) {
      len.push_back(len[x] + 2);
      link.push_back(x == 0 ? 1 : next[find(link[x])][c]);
      parent.push_back(x);
      next.push_back({});
      next[x][c] = len.size() - 1;
    }
    return last = next[x][c];
  }

  // result[v]: the number of occurrences in s of the palindrome of node v >= 2.
  std::vector<int> Occurrences() const {
    std::vector<int> result(len.size());  // first, how often v was last, walking s again
    for (int i = 0, v = 1; i < (int)s.size(); i++) {
      while (len[v] == i || s[i - len[v] - 1] != s[i]) v = link[v];
      v = next[v][s[i]];
      result[v]++;
    }
    for (int v = len.size() - 1; v >= 2; v--) result[link[v]] += result[v];
    return result;
  }
};
