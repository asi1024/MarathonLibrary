#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <random>
#include <set>
#include <vector>

#include "snippets/data_structure/binary_trie.h"

namespace {

// Random inserts and erases of present elements against std::multiset, checking every query.
template <int BITS>
void ExpectMatchesMultiset(uint64_t seed) {
  std::mt19937_64 rng(seed);
  const uint64_t mask = BITS == 64 ? ~uint64_t(0) : (uint64_t(1) << BITS) - 1;
  for (int t = 0; t < 100; t++) {
    const uint64_t values = 1 + rng() % 12;  // few distinct values, so that they repeat
    std::vector<uint64_t> pool(values);
    for (uint64_t& x : pool) x = rng() & mask;
    BinaryTrie<BITS> trie;
    std::multiset<uint64_t> expected;
    for (int q = 0; q < 60; q++) {
      const uint64_t x = pool[rng() % values];
      if (expected.empty() || rng() % 2) {
        trie.insert(x);
        expected.insert(x);
      } else {
        const uint64_t y = *std::next(expected.begin(), rng() % expected.size());
        trie.erase(y);
        expected.erase(expected.find(y));
      }
      ASSERT_EQ(trie.size(), (int)expected.size());
      ASSERT_EQ(trie.empty(), expected.empty());
      for (uint64_t y : pool) ASSERT_EQ(trie.count(y), (int)expected.count(y));
      const uint64_t z = rng() & mask;
      std::vector<uint64_t> xored;
      for (uint64_t v : expected) xored.push_back(v ^ z);
      std::sort(xored.begin(), xored.end());
      for (int k = 0; k < (int)xored.size(); k++) ASSERT_EQ(trie.Kth(k, z), xored[k]);
    }
  }
}

TEST(BinaryTrieTest, MatchesMultisetOnFewBits) { ExpectMatchesMultiset<3>(1); }

TEST(BinaryTrieTest, MatchesMultisetOn30Bits) { ExpectMatchesMultiset<30>(2); }

TEST(BinaryTrieTest, MatchesMultisetOn64Bits) { ExpectMatchesMultiset<64>(3); }

TEST(BinaryTrieTest, EraseRemovesOneCopy) {
  BinaryTrie<4> trie;
  trie.insert(5);
  trie.insert(5);
  trie.insert(15);
  trie.erase(5);
  EXPECT_EQ(trie.count(5), 1);
  EXPECT_EQ(trie.size(), 2);
  EXPECT_EQ(trie.Kth(0), 5u);
  EXPECT_EQ(trie.Kth(1), 15u);
}

}  // namespace
