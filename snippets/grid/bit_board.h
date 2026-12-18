#pragma once

#include "snippets/grid/layout.h"


// A set of cells of an H x W grid as bits of Words, with the Index, SIZE and directions of Grid.
//
// Example: the cells that (sy, sx) reaches, and the distance to (ty, tx).
//
//   constexpr int SIZE = 52 * 51 + 1;  // H, W <= 50
//   using Board = BitBoard<uint64_t, SIZE>;
//   const Board area = Board::Area();  // all the cells, once
//   Board open = area;
//   open.Reset(Board::Index(y, x));    // but (y, x)
//   Board reached = open.Reachable(Board::Index(sy, sx));
//   int count = reached.Count();
//   int d = open.Distance(Board::Index(sy, sx), Board::Index(ty, tx));  // -1 if not reached
//   Board next = (reached.Expand() & area).AndNot(reached);             // the cells next to them
//   next.ForEach([&](int v) { auto [y, x] = Board::FromIndex(v); });

template <typename Word, int SIZE>
struct BitBoard {
  static constexpr int left_margin = 1;
  static constexpr int top_margin = 1;
  static constexpr int right_margin = 0;
  static constexpr int bottom_margin = 1;
  static constexpr int BITS = int(sizeof(Word)) * 8;
  static constexpr int WORDS = (SIZE + BITS - 1) / BITS;

  std::array<Word, WORDS> data = {};

  static constexpr int Stride() { return W + left_margin + right_margin; }
  static constexpr int Rows() { return H + top_margin + bottom_margin; }
  static constexpr int Index(int y, int x) { return (y + top_margin) * Stride() + (x + left_margin); }
  static constexpr std::pair<int, int> FromIndex(int index) {
    return {index / Stride() - top_margin, index % Stride() - left_margin};
  }
  static constexpr int Delta(int dir) { return dy[dir] * Stride() + dx[dir]; }
  template <int DIR>
  static constexpr int Delta() { return dy[DIR] * Stride() + dx[DIR]; }

  static constexpr int UsedWords() {
    const int used = (Rows() * Stride() + BITS - 1) / BITS;
    return used < WORDS ? used : WORDS;
  }

  static constexpr int PopCount(Word word) {
    if constexpr (BITS <= 64) return std::popcount(uint64_t(word));
    else return std::popcount(uint64_t(word)) + std::popcount(uint64_t(word >> 64));
  }

  static constexpr int CountrZero(Word word) {
    if constexpr (BITS <= 64) {
      return std::countr_zero(uint64_t(word));
    } else {
      const uint64_t low = uint64_t(word);
      return low ? std::countr_zero(low) : 64 + std::countr_zero(uint64_t(word >> 64));
    }
  }

  // All the H x W cells, in O(HW): build it once, not in a loop.
  static BitBoard Area() {
    assert(Rows() * Stride() <= SIZE);
    BitBoard result;
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) result.Set(Index(y, x));
    }
    return result;
  }

  inline void Clear() { data.fill(0); }
  inline bool Get(int index) const { return data[index / BITS] >> (index % BITS) & 1; }
  inline void Set(int index) { data[index / BITS] |= Word(1) << (index % BITS); }
  inline void Reset(int index) { data[index / BITS] &= ~(Word(1) << (index % BITS)); }
  inline void Flip(int index) { data[index / BITS] ^= Word(1) << (index % BITS); }

  inline bool Any() const {
    const int n = UsedWords();
    Word acc = 0;
    for (int i = 0; i < n; i++) acc |= data[i];
    return acc != 0;
  }

  inline int Count() const {
    const int n = UsedWords();
    int total = 0;
    for (int i = 0; i < n; i++) total += PopCount(data[i]);
    return total;
  }

  inline bool operator==(const BitBoard& other) const {
    const int n = UsedWords();
    for (int i = 0; i < n; i++) {
      if (data[i] != other.data[i]) return false;
    }
    return true;
  }

  inline BitBoard& operator|=(const BitBoard& other) {
    const int n = UsedWords();
    for (int i = 0; i < n; i++) data[i] |= other.data[i];
    return *this;
  }
  inline BitBoard& operator&=(const BitBoard& other) {
    const int n = UsedWords();
    for (int i = 0; i < n; i++) data[i] &= other.data[i];
    return *this;
  }
  inline BitBoard& operator^=(const BitBoard& other) {
    const int n = UsedWords();
    for (int i = 0; i < n; i++) data[i] ^= other.data[i];
    return *this;
  }
  inline BitBoard operator|(const BitBoard& other) const { return BitBoard(*this) |= other; }
  inline BitBoard operator&(const BitBoard& other) const { return BitBoard(*this) &= other; }
  inline BitBoard operator^(const BitBoard& other) const { return BitBoard(*this) ^= other; }

  inline BitBoard AndNot(const BitBoard& other) const {
    const int n = UsedWords();
    BitBoard result;
    for (int i = 0; i < n; i++) result.data[i] = data[i] & ~other.data[i];
    return result;
  }

  BitBoard Shift(int dir) const {
    const int delta = Delta(dir);
    const int n = UsedWords();
    BitBoard result;
    if (delta >= 0) {
      const int words = delta / BITS, bits = delta % BITS;
      for (int i = n - 1; i >= 0; i--) {
        const int src = i - words;
        Word value = 0;
        if (src >= 0) {
          value = Word(data[src] << bits);
          if (bits > 0 && src > 0) value |= Word(data[src - 1] >> (BITS - bits));
        }
        result.data[i] = value;
      }
    } else {
      const int words = -delta / BITS, bits = -delta % BITS;
      for (int i = 0; i < n; i++) {
        const int src = i + words;
        Word value = 0;
        if (src < n) {
          value = Word(data[src] >> bits);
          if (bits > 0 && src + 1 < n) value |= Word(data[src + 1] << (BITS - bits));
        }
        result.data[i] = value;
      }
    }
    return result;
  }

  BitBoard Expand() const {
    const int n = UsedWords(), stride = Stride();
    assert(Delta(0) == 1 && Delta(2) == -1 && Delta(1) == stride && Delta(3) == -stride);
    const int words = stride / BITS, bits = stride % BITS;
    BitBoard result;
    for (int i = 0; i < n; i++) {
      const Word cur = data[i];
      Word acc = Word(cur << 1) | Word(cur >> 1);
      if (i > 0) acc |= Word(data[i - 1] >> (BITS - 1));
      if (i + 1 < n) acc |= Word(data[i + 1] << (BITS - 1));
      const int down = i - words;
      if (down >= 0) {
        acc |= Word(data[down] << bits);
        if (bits > 0 && down > 0) acc |= Word(data[down - 1] >> (BITS - bits));
      }
      const int up = i + words;
      if (up < n) {
        acc |= Word(data[up] >> bits);
        if (bits > 0 && up + 1 < n) acc |= Word(data[up + 1] << (BITS - bits));
      }
      result.data[i] = acc;
    }
    return result;
  }

  bool Advance(const BitBoard& passable, BitBoard& reached) {
    const int n = UsedWords();
    BitBoard next = Expand();
    Word any = 0;
    for (int i = 0; i < n; i++) {
      const Word grown = next.data[i] & passable.data[i] & ~reached.data[i];
      next.data[i] = grown;
      reached.data[i] |= grown;
      any |= grown;
    }
    *this = next;
    return any != 0;
  }

  BitBoard Reachable(int start) const {
    BitBoard reached;
    if (!Get(start)) return reached;
    reached.Set(start);
    BitBoard frontier = reached;
    while (frontier.Advance(*this, reached)) {
    }
    return reached;
  }

  int Distance(int src, int dest) const {
    if (!Get(src) || !Get(dest)) return -1;
    BitBoard reached;
    reached.Set(src);
    BitBoard frontier = reached;
    for (int step = 0;; step++) {
      if (frontier.Get(dest)) return step;
      if (!frontier.Advance(*this, reached)) return -1;
    }
  }

  template <typename F>
  inline void ForEach(F apply) const {
    const int n = UsedWords();
    for (int i = 0; i < n; i++) {
      Word word = data[i];
      while (word != 0) {
        apply(i * BITS + CountrZero(word));
        word &= Word(word - 1);
      }
    }
  }

  void Dump(std::ostream& os) const {
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) os << (Get(Index(y, x)) ? '#' : '.');
      os << "\n";
    }
  }
};
