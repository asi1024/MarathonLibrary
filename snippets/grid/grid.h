#pragma once

#include "snippets/grid/layout.h"


// An H x W grid with a margin around it in one array, so that a step is an addition to the index
// and a step off the grid ends in the margin, diagonal ones too. Set H and W (of layout.h) first;
// SIZE must be at least (H + 2) * (W + 1) + 1, as the lower right of the last cell is one past the
// margin. The directions are 0: right, 1: down, 2: left, 3: up.
//
// Example: BFS from (sy, sx) on a map of '.' and '#'.
//
//   constexpr int SIZE = 52 * 51 + 1;  // H, W <= 50
//   std::cin >> H >> W;
//   Grid<char, SIZE> cell;
//   cell.Init('.', '#');  // the margin is '#'
//   cell.Read();
//   Grid<int, SIZE> dist;
//   dist.Init(-1, -1);
//   std::vector<int> queue{cell.Index(sy, sx)};
//   dist[queue[0]] = 0;
//   REP(i, queue.size()) {
//     const int v = queue[i];
//     cell.ForNext(v, [&](int u, int dir) {
//       if (cell[u] == '#' || dist[u] >= 0) return;
//       dist[u] = dist[v] + 1;
//       queue.push_back(u);
//     });
//   }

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
    assert(Rows() * Stride() < SIZE);
    std::fill(data.begin(), data.begin() + Rows() * Stride() + 1, margin);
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
