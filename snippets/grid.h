#pragma once


int H, W;

constexpr int dy[4] = {0, 1, 0, -1};
constexpr int dx[4] = {1, 0, -1, 0};


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/grid.h
template <typename T, int SIZE>
struct Grid {
  static constexpr int left_margin = 1;
  static constexpr int top_margin = 1;
  static constexpr int right_margin = 0;
  static constexpr int bottom_margin = 1;

  std::array<T, SIZE> data;

  static constexpr int Stride() { return W + left_margin + right_margin; }
  static constexpr int Rows() { return H + top_margin + bottom_margin; }
  static constexpr int Index(int y, int x) { return (y + top_margin) * Stride() + (x + left_margin); }
  static constexpr std::pair<int, int> FromIndex(int index) {
    return {index / Stride() - top_margin, index % Stride() - left_margin};
  }

  static constexpr int Delta(int dir) { return dy[dir] * Stride() + dx[dir]; }
  template <int DIR>
  static constexpr int Delta() { return dy[DIR] * Stride() + dx[DIR]; }
  static constexpr int Next(int dir) { return Delta(dir); }
  static constexpr int Next(int index, int dir) { return index + Delta(dir); }

  inline T& operator[](int index) { return data[index]; }
  inline const T& operator[](int index) const { return data[index]; }

  void Init(const T& inside, const T& margin) {
    assert(Rows() * Stride() <= SIZE);
    std::fill(data.begin(), data.begin() + Rows() * Stride(), margin);
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        data[Index(y, x)] = inside;
      }
    }
  }

  template <typename F>
  inline void ForNext(int index, F apply) const {
    apply(index + Delta<0>(), 0);  // RIGHT
    apply(index + Delta<1>(), 1);  // DOWN
    apply(index + Delta<2>(), 2);  // LEFT
    apply(index + Delta<3>(), 3);  // UP
  }

  void Read() {
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        std::cin >> data[Index(y, x)];
      }
    }
  }
};


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/grid.h
template <int SIZE>
struct Wall {
  static constexpr int left_margin = 1;
  static constexpr int top_margin = 1;
  static constexpr int right_margin = 0;
  static constexpr int bottom_margin = 1;
  static_assert(left_margin >= 1 && top_margin >= 1 && bottom_margin >= 1);

  std::array<uint8_t, SIZE> can_move;

  static constexpr int Stride() { return W + left_margin + right_margin; }
  static constexpr int Rows() { return H + top_margin + bottom_margin; }
  static constexpr int Index(int y, int x) { return (y + top_margin) * Stride() + (x + left_margin); }
  static constexpr std::pair<int, int> FromIndex(int index) {
    return {index / Stride() - top_margin, index % Stride() - left_margin};
  }

  static constexpr int Delta(int dir) { return dy[dir] * Stride() + dx[dir]; }
  template <int DIR>
  static constexpr int Delta() { return dy[DIR] * Stride() + dx[DIR]; }
  static constexpr int Next(int dir) { return Delta(dir); }
  static constexpr int Next(int index, int dir) { return index + Delta(dir); }

  void Init() {
    assert(Rows() * Stride() <= SIZE);
    std::fill(can_move.begin(), can_move.begin() + Rows() * Stride(), 0);
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        uint8_t bit = 0;
        if (x + 1 < W) bit |= 1 << 0;  // RIGHT
        if (y + 1 < H) bit |= 1 << 1;  // DOWN
        if (x > 0) bit |= 1 << 2;      // LEFT
        if (y > 0) bit |= 1 << 3;      // UP
        can_move[Index(y, x)] = bit;
      }
    }
  }

  inline bool CanMove(int index, int dir) const { return can_move[index] >> dir & 1; }
  inline bool HasWall(int index, int dir) const { return !CanMove(index, dir); }

  inline void AddWall(int index, int dir) {
    can_move[index] &= uint8_t(~(1 << dir));
    can_move[index + Delta(dir)] &= uint8_t(~(1 << (dir ^ 2)));
  }

  inline void RemoveWall(int index, int dir) {
    can_move[index] |= uint8_t(1 << dir);
    can_move[index + Delta(dir)] |= uint8_t(1 << (dir ^ 2));
  }

  template <typename F>
  inline void ForNext(int index, F apply) const {
    const int mask = can_move[index];
    if (mask >> 0 & 1) apply(index + Delta<0>(), 0);  // RIGHT
    if (mask >> 1 & 1) apply(index + Delta<1>(), 1);  // DOWN
    if (mask >> 2 & 1) apply(index + Delta<2>(), 2);  // LEFT
    if (mask >> 3 & 1) apply(index + Delta<3>(), 3);  // UP
  }

  std::array<int, SIZE> right_sum;
  std::array<int, SIZE> down_sum;

  void BuildWallPrefixSum() {
    const int stride = Stride();
    for (int y = 0; y < Rows(); y++) {
      for (int x = 0; x < stride; x++) {
        const int i = y * stride + x;
        int right = (can_move[i] >> 0 & 1) ^ 1;  // RIGHT
        int down = (can_move[i] >> 1 & 1) ^ 1;   // DOWN
        if (y > 0) {
          right += right_sum[i - stride];
          down += down_sum[i - stride];
        }
        if (x > 0) {
          right += right_sum[i - 1];
          down += down_sum[i - 1];
        }
        if (y > 0 && x > 0) {
          right -= right_sum[i - stride - 1];
          down -= down_sum[i - stride - 1];
        }
        right_sum[i] = right;
        down_sum[i] = down;
      }
    }
  }

  inline int RectSum(const std::array<int, SIZE>& sum, int top, int left, int bottom, int right) {
    static bool dirty = true;
    if (dirty) {
      BuildWallPrefixSum();
      dirty = false;
    }
    return sum[Index(bottom, right)] - sum[Index(top - 1, right)] - sum[Index(bottom, left - 1)] +
           sum[Index(top - 1, left - 1)];
  }

  int CountWall(int top, int left, int bottom, int right) {
    assert(0 <= top && top < bottom && bottom <= H);
    assert(0 <= left && left < right && right <= W);
    int total = 0;
    if (right - left >= 2) total += RectSum(right_sum, top, left, bottom - 1, right - 2);
    if (bottom - top >= 2) total += RectSum(down_sum, top, left, bottom - 2, right - 1);
    return total;
  }

  void Read() {
    std::string line;
    for (int y = 0; y < H; y++) {
      std::cin >> line;
      for (int x = 0; x + 1 < W; x++) {
        if (line[x] == '1') AddWall(Index(y, x), 0);  // RIGHT
      }
    }
    for (int y = 0; y + 1 < H; y++) {
      std::cin >> line;
      for (int x = 0; x < W; x++) {
        if (line[x] == '1') AddWall(Index(y, x), 1);  // DOWN
      }
    }
  }

  template <typename F>
  void DumpCells(std::ostream& os, int cell_width, F apply) const {
    const std::string bar(cell_width, '-'), gap(cell_width, ' ');
    for (int x = 0; x < W; x++) os << '+' << (HasWall(Index(0, x), 3) ? bar : gap);  // UP
    os << "+\n";
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        os << (HasWall(Index(y, x), 2) ? '|' : ' ');  // LEFT
        apply(os, Index(y, x));
      }
      os << (HasWall(Index(y, W - 1), 0) ? '|' : ' ') << "\n";  // RIGHT
      for (int x = 0; x < W; x++) os << '+' << (HasWall(Index(y, x), 1) ? bar : gap);  // DOWN
      os << "+\n";
    }
  }

  void Dump(std::ostream& os, int cell_width = 1) const {
    const std::string gap(cell_width, ' ');
    DumpCells(os, cell_width, [&](std::ostream& out, int) { out << gap; });
  }

  template <typename G>
  void Dump(std::ostream& os, const G& grid, int cell_width) const {
    DumpCells(os, cell_width,
              [&](std::ostream& out, int index) { out << std::setw(cell_width) << grid[index]; });
  }
};


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/grid.h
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
    if constexpr (BITS <= 64) return std::countr_zero(uint64_t(word));
    const uint64_t low = uint64_t(word);
    return low ? std::countr_zero(low) : 64 + std::countr_zero(uint64_t(word >> 64));
  }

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
