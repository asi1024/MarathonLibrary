#include <gtest/gtest.h>

#include <map>
#include <random>
#include <string>
#include <vector>

#include "snippets/string/eertree.h"

namespace {

// The palindrome of node v >= 2, from its ends inwards.
std::string Palindrome(const Eertree<26>& tree, int v) {
  std::string half;
  for (; v >= 2; v = tree.parent[v]) {
    const auto& next = tree.next[tree.parent[v]];
    for (int c = 0; c < 26; c++) {
      if (next[c] == v) half += char('a' + c);
    }
    if (tree.len[v] == 1) return half + std::string(half.rbegin() + 1, half.rend());
  }
  return half + std::string(half.rbegin(), half.rend());
}

TEST(EertreeTest, OccurrencesMatchAllSubstrings) {
  std::mt19937 rng(1);
  for (int t = 0; t < 2000; t++) {
    const int n = rng() % 21, sigma = 1 + rng() % 3;
    std::string s;
    Eertree<26> tree;
    for (int i = 0; i < n; i++) {
      s += char('a' + rng() % sigma);
      tree.push_back(s.back() - 'a');
      if (rng() % 8 == 0) tree.Occurrences();  // leaves the tree as it is
    }

    std::map<std::string, int> expected, actual;
    for (int l = 0; l < n; l++) {
      for (int r = l + 1; r <= n; r++) {
        const std::string x = s.substr(l, r - l);
        if (x == std::string(x.rbegin(), x.rend())) expected[x]++;
      }
    }
    const std::vector<int> occurrences = tree.Occurrences();
    ASSERT_EQ(occurrences.size(), tree.len.size());
    for (int v = 2; v < (int)tree.len.size(); v++) actual[Palindrome(tree, v)] = occurrences[v];
    EXPECT_EQ(actual, expected);
  }
}

}  // namespace
