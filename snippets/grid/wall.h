#pragma once

#include "snippets/grid/layout.h"


// The walls between the cells of an H x W grid, with the Index, SIZE and directions of Grid. Init()
// leaves only those around the grid, which stay. Read() adds those of the input, '1' for a wall: H
// lines of W - 1 for the right sides of the cells, then H - 1 lines of W for the lower sides.
// CountWall rebuilds two prefix sums in O(HW) on its first call after a wall is added or removed:
// it is for walls that change seldom, not for a loop that changes them between the counts.
//
// Example: BFS from (sy, sx).
//
//   constexpr int SIZE = 52 * 51 + 1;  // H, W <= 50
//   std::cin >> H >> W;
//   Wall<SIZE> wall;
//   wall.Init();
//   wall.Read();
//   Grid<int, SIZE> dist;  // of grid.h
//   dist.Init(-1, -1);
//   std::vector<int> queue{wall.Index(sy, sx)};
//   dist[queue[0]] = 0;
//   REP(i, queue.size()) {
//     const int v = queue[i];
//     wall.ForNext(v, [&](int u, int dir) {  // only where no wall is in the way
//       if (dist[u] >= 0) return;
//       dist[u] = dist[v] + 1;
//       queue.push_back(u);
//     });
//   }
//
//   wall.AddWall(wall.Index(y, x), 0);                     // on the right of (y, x)
//   int count = wall.CountWall(top, left, bottom, right);  // inside [top, bottom) x [left, right)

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
    sum_dirty = true;
  }

  inline bool CanMove(int index, int dir) const { return can_move[index] >> dir & 1; }
  inline bool HasWall(int index, int dir) const { return !CanMove(index, dir); }

  inline void AddWall(int index, int dir) {
    can_move[index] &= uint8_t(~(1 << dir));
    can_move[index + Delta(dir)] &= uint8_t(~(1 << (dir ^ 2)));
    sum_dirty = true;
  }

  // Only between two cells: the walls around the grid stay.
  inline void RemoveWall(int index, int dir) {
    [[maybe_unused]] const auto [y, x] = FromIndex(index + Delta(dir));
    assert(0 <= y && y < H && 0 <= x && x < W);
    can_move[index] |= uint8_t(1 << dir);
    can_move[index + Delta(dir)] |= uint8_t(1 << (dir ^ 2));
    sum_dirty = true;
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
  bool sum_dirty = true;  // the walls have changed since the sums were built

  void BuildWallPrefixSum() {
    sum_dirty = false;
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
    if (sum_dirty) BuildWallPrefixSum();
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
