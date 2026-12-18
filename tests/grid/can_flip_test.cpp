#include <gtest/gtest.h>

// The snippets rely on snippets/common/prelude.h for the standard headers.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

#define REP(i, n) for (int i = 0; i < (int)(n); i++)

#include "snippets/grid/can_flip.h"
#include "snippets/grid/grid.h"

namespace {

// The parts of the cells of the given value, by 4 or 8 directions. Those of 0 include the outside
// of the grid as a ring of cells around it.
template <typename Cells>
int Components(const Cells& cell, char value, int directions) {
  std::vector<std::vector<char>> a(H + 2, std::vector<char>(W + 2, 0));
  REP(y, H) REP(x, W) a[y + 1][x + 1] = cell[Cells::Index(y, x)];
  int ret = 0;
  REP(sy, H + 2) REP(sx, W + 2) {
    if (a[sy][sx] != value) continue;
    ret++;
    std::vector<std::pair<int, int>> stack = {{sy, sx}};
    a[sy][sx] = 2;
    while (!stack.empty()) {
      const auto [y, x] = stack.back();
      stack.pop_back();
      for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
          if (directions == 4 && i != 0 && j != 0) continue;
          const int ny = y + i, nx = x + j;
          if (ny < 0 || ny >= H + 2 || nx < 0 || nx >= W + 2 || a[ny][nx] != value) continue;
          a[ny][nx] = 2;
          stack.push_back({ny, nx});
        }
      }
    }
  }
  return ret;
}

// Whether the set is in one piece by `set` directions, and the rest by `rest`, or anyhow if 0.
template <typename Cells>
bool Holds(const Cells& cell, int set, int rest) {
  return Components(cell, 1, set) == 1 && (rest == 0 || Components(cell, 0, rest) == 1);
}

// The parts of the cells of the given value among the 8 around (y, x), by 4 or 8 directions, of
// those that touch (y, x) by the same directions. Off the grid is 0.
template <typename Cells>
int PartsAround(const Cells& cell, int y, int x, char value, int directions) {
  auto at = [&](int i, int j) {
    const int ny = y + i, nx = x + j;
    return 0 <= ny && ny < H && 0 <= nx && nx < W ? cell[Cells::Index(ny, nx)] : 0;
  };
  int part[3][3];
  int ret = 0;
  REP(i, 3) REP(j, 3) part[i][j] = -1;
  REP(si, 3) REP(sj, 3) {
    if ((si == 1 && sj == 1) || at(si - 1, sj - 1) != value || part[si][sj] >= 0) continue;
    std::vector<std::pair<int, int>> stack = {{si, sj}};
    part[si][sj] = 0;
    bool touches = false;
    while (!stack.empty()) {
      const auto [i, j] = stack.back();
      stack.pop_back();
      touches |= directions == 8 || i == 1 || j == 1;
      REP(ni, 3) REP(nj, 3) {
        const int dist = std::abs(ni - i) + std::abs(nj - j);
        if (dist == 0 || std::max(std::abs(ni - i), std::abs(nj - j)) > 1) continue;
        if ((directions == 4 && dist != 1) || (ni == 1 && nj == 1)) continue;
        if (at(ni - 1, nj - 1) != value || part[ni][nj] >= 0) continue;
        part[ni][nj] = 0;
        stack.push_back({ni, nj});
      }
    }
    ret += touches;
  }
  return ret;
}

// Every set of cells and every cell, against a search of the grid before and after the flip. The
// Grid is exactly as large as it asks for, so that reading past it shows up in a sanitizer.
template <int ROWS, int COLS>
void CheckAllSets() {
  using Cells = Grid<char, (ROWS + 2) * (COLS + 1) + 1>;
  H = ROWS, W = COLS;
  const int set_directions[6] = {4, 4, 8, 8, 4, 8};
  const int rest_directions[6] = {8, 4, 4, 8, 0, 0};
  REP(set, 1 << (H * W)) {
    Cells cell;
    cell.Init(0, 0);
    REP(i, H * W) cell[Cells::Index(i / W, i % W)] = set >> i & 1;
    REP(i, H * W) {
      const int y = i / W, x = i % W, v = Cells::Index(y, x);
      const auto in = [&](int dy, int dx) {
        return cell[v + dy * Cells::Stride() + dx] == 1;
      };
      // The same with the bits of set as an H x W array, without a margin, read or given.
      const auto plain = [&](int dy, int dx) {
        const int ny = y + dy, nx = x + dx;
        return 0 <= ny && ny < H && 0 <= nx && nx < W && (set >> (ny * W + nx) & 1);
      };
      const CellsAround c(in), c_plain(plain);
      const CellsAround c_given(plain(0, 1), plain(-1, 1), plain(-1, 0), plain(-1, -1),
                                plain(0, -1), plain(1, -1), plain(1, 0), plain(1, 1));
      const bool can[6] = {CanFlip48(c), CanFlip44(c), CanFlip84(c),
                           CanFlip88(c), CanFlip4(c),  CanFlip8(c)};
      const bool can_plain[6] = {CanFlip48(c_plain), CanFlip44(c_plain), CanFlip84(c_plain),
                                 CanFlip88(c_plain), CanFlip4(c_plain),  CanFlip8(c_plain)};
      const bool can_given[6] = {CanFlip48(c_given), CanFlip44(c_given), CanFlip84(c_given),
                                 CanFlip88(c_given), CanFlip4(c_given),  CanFlip8(c_given)};
      ASSERT_EQ(c.Set4(), PartsAround(cell, y, x, 1, 4) == 1);
      ASSERT_EQ(c.Set8(), PartsAround(cell, y, x, 1, 8) == 1);
      ASSERT_EQ(c.Rest4(), PartsAround(cell, y, x, 0, 4) == 1);
      ASSERT_EQ(c.Rest8(), PartsAround(cell, y, x, 0, 8) == 1);
      REP(k, 6) {
        const int set_dir = set_directions[k], rest_dir = rest_directions[k];
        ASSERT_EQ(can_plain[k], can[k]);
        ASSERT_EQ(can_given[k], can[k]);
        // Among the 8 cells, the set touching v in one part, and so the rest, by the directions.
        ASSERT_EQ(can[k], PartsAround(cell, y, x, 1, set_dir) == 1 &&
                              (rest_dir == 0 || PartsAround(cell, y, x, 0, rest_dir) == 1))
            << k;
        // Every set that holds the pattern, with v in it or not: so the flip both ways.
        if (!Holds(cell, set_dir, rest_dir)) continue;
        cell[v] ^= 1;
        const bool kept = Holds(cell, set_dir, rest_dir);
        cell[v] ^= 1;
        if (can[k]) {
          ASSERT_TRUE(kept) << k;
        }
        if (k < 3) {  // exact
          ASSERT_EQ(can[k], kept) << k;
        }
      }
    }
  }
}

TEST(CanFlipTest, AllSetsOf3x4) { CheckAllSets<3, 4>(); }
TEST(CanFlipTest, AllSetsOf4x3) { CheckAllSets<4, 3>(); }
TEST(CanFlipTest, AllSetsOf1x4) { CheckAllSets<1, 4>(); }

}  // namespace
