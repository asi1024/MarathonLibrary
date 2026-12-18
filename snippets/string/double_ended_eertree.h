#pragma once

#include <array>
#include <cassert>
#include <vector>


// The eertree of a string s over [0, SIGMA) that grows and shrinks at both ends, holding exactly
// the distinct palindromes of s: O(log n) per push and O(1) per pop, n the number of pushes. A
// push takes c in [0, SIGMA), e.g. c = x - 'a' for a lowercase letter x.
// Q. Wang, M. Yang, X. Zhu, "Double-ended palindromic trees in linear time".
template <int SIGMA = 26>
class DoubleEndedEertree {
public:
  struct Node {
    std::array<int, SIGMA> next;  // next[c]: c str(v) c, or 0 if none
    int len, link, parent;        // link: the longest proper palindromic suffix
    // quick: the longest proper palindromic suffix of str(link) whose preceding character in str(v)
    // differs from that of str(link); a search jumps there when link does not fit.
    int quick;
    // refs: the number of nodes whose link is v, plus that of the prefixes of s whose longest
    // palindromic suffix is str(v), as many as the suffixes whose longest palindromic prefix it
    // is. str(v) is in s iff refs > 0.
    int refs;
  };
  // Node 0 has length -1 and node 1 is the empty string; deleted nodes stay, cut off the tree.
  std::vector<Node> nodes = {{{}, -1, 0, 0, 0, 0}, {{}, 0, 0, 0, 0, 0}};
  int count = 0;  // the number of distinct non-empty palindromes in s
  // s is ch[head, tail). surf[0][i] / surf[1][i]: the palindrome starting / ending at i that is a
  // surface (no other palindrome has it as a prefix or suffix), or 1 if none.
  int head, tail;
  std::vector<int> ch, surf[2];

  // n: the maximum number of pushes.
  DoubleEndedEertree(int n) : head(n), tail(n), ch(2 * n), surf{ch, ch} { nodes.reserve(n + 2); }

  inline int size() const { return tail - head; }
  inline bool empty() const { return head == tail; }
  // The nodes of the longest palindromic prefix and suffix of s.
  inline int Prefix() const { return empty() ? 1 : surf[0][head]; }
  inline int Suffix() const { return empty() ? 1 : surf[1][tail - 1]; }

  inline void push_front(int c) { Push(0, c); }
  inline void push_back(int c) { Push(1, c); }
  inline void pop_front() { Pop(0); }
  inline void pop_back() { Pop(1); }

private:
  // At the front (side 0) or the back (side 1), d steps inwards from the end. Prefixes at the front
  // play the part of suffixes at the back: a palindrome reads the same both ways.
  void Push(int side, int c) {
    assert(0 <= c && c < SIGMA);
    const int d = side ? -1 : 1, end = side ? tail - 1 : head, p = end - d, n = size();
    // Whether u at the end is preceded by c, so that c str(u) c is at the end after the push.
    auto ok = [&](int u) {
      const int l = nodes[u].len;
      return l < 0 || (l < n && ch[end + d * l] == c);
    };
    // The longest of u and its palindromic suffixes that is ok.
    auto find = [&](int u) {
      while (!ok(u)) u = ok(nodes[u].link) ? nodes[u].link : nodes[u].quick;
      return u;
    };
    const int x = find(n ? surf[side][end] : 0);
    ch[p] = c;
    int v = nodes[x].next[c];
    if (v == 0) {
      v = nodes.size();
      const int w = x == 0 ? 1 : nodes[find(nodes[x].link)].next[c], u = nodes[w].link;
      const bool same = u != 0 && ch[p + d * nodes[w].len] == ch[p + d * nodes[u].len];
      nodes.push_back({{}, nodes[x].len + 2, w, x, same ? nodes[w].quick : u, 0});
      nodes[x].next[c] = v;
      nodes[w].refs++;
      count++;
    }
    side ? tail++ : head--;
    // v, at the end, is a surface. It covers link(v) at its other end, which was one if any.
    const int q = p + d * (nodes[v].len - 1), w = nodes[v].link;
    surf[side][p] = v, surf[side ^ 1][p] = 1, surf[side ^ 1][q] = v;
    const int e = q - d * (nodes[w].len - 1);
    if (nodes[w].len > 0 && surf[side][e] == w) surf[side][e] = 1;
    nodes[v].refs++;
  }

  void Pop(int side) {
    const int d = side ? -1 : 1, p = side ? tail - 1 : head;
    const int v = surf[side][p], w = nodes[v].link, q = p + d * (nodes[v].len - 1);
    if (--nodes[v].refs == 0) {  // v occurred only here
      nodes[nodes[v].parent].next[ch[p]] = 0;
      nodes[w].refs--;
      count--;
    }
    // link(v) at the other end of v becomes a surface unless a longer one ends with it.
    const int e = q - d * (nodes[w].len - 1);
    const bool uncovered = nodes[w].len > 0 && nodes[surf[side][e]].len < nodes[w].len;
    if (uncovered) surf[side][e] = w;
    surf[side ^ 1][q] = uncovered ? w : 1;
    side ? tail-- : head++;
  }
};
