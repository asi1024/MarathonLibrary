#include <gtest/gtest.h>

#include <random>
#include <string>
#include <vector>

#include "snippets/string/aho_corasick.h"

namespace {

std::string RandomString(std::mt19937& rng, int n, int sigma) {
  std::string s;
  for (int i = 0; i < n; i++) s += char('a' + rng() % sigma);
  return s;
}

TEST(AhoCorasickTest, OccurrencesMatchEachPatternAtEachPosition) {
  std::mt19937 rng(1);
  for (int t = 0; t < 2000; t++) {
    const int k = rng() % 8, sigma = 1 + rng() % 3;
    std::vector<std::string> patterns;  // equal ones too
    for (int i = 0; i < k; i++) patterns.push_back(RandomString(rng, 1 + rng() % 5, sigma));

    AhoCorasick ac;
    std::vector<int> nodes;
    for (const std::string& s : patterns) nodes.push_back(ac.Add(s));
    ac.Build();
    for (int u = 0; u < 2; u++) {
      const std::string text = RandomString(rng, rng() % 25, sigma);
      const std::vector<int> occurrences = ac.Occurrences(text);
      for (int i = 0; i < k; i++) {
        int expected = 0;
        for (size_t p = 0; p < text.size(); p++) {
          expected += text.compare(p, patterns[i].size(), patterns[i]) == 0;
        }
        EXPECT_EQ(occurrences[nodes[i]], expected);
      }
    }
  }
}

}  // namespace
