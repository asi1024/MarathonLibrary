#include <gtest/gtest.h>

// The snippets rely on snippets/common/prelude.h for the standard headers.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "snippets/grid/bit_board.h"
#include "snippets/grid/grid.h"
#include "snippets/grid/wall.h"

namespace {

// layout.h leaves the direction numbers bare, so the tests name them here.
constexpr int RIGHT = 0, DOWN = 1, LEFT = 2, UP = 3;

constexpr int kSize = 64 * 64;
using Board = Grid<int, kSize>;
using Walls = Wall<kSize>;
using Bits = BitBoard<uint64_t, kSize>;
using Bits32 = BitBoard<uint32_t, kSize>;
using Bits128 = BitBoard<unsigned __int128, kSize>;
using Packed = BitBoard<unsigned __int128, 128>;  // one word holding several rows

// H and W are the size of the playable area; the margins are on top of that.
void SetSize(int rows, int cols) {
  H = rows;
  W = cols;
}

int Ix(int y, int x) { return Board::Index(y, x); }

// Read pulls from std::cin, so the tests hand it a buffer of their own.
class CinInput {
public:
  explicit CinInput(const std::string& text)
      : stream_(text), saved_(std::cin.rdbuf(stream_.rdbuf())) {}
  ~CinInput() { std::cin.rdbuf(saved_); }

private:
  std::istringstream stream_;
  std::streambuf* saved_;
};

TEST(GridTest, MarginDefaults) {
  EXPECT_EQ(Board::left_margin, 1);
  EXPECT_EQ(Board::top_margin, 1);
  EXPECT_EQ(Board::right_margin, 0);
  EXPECT_EQ(Board::bottom_margin, 1);
  EXPECT_EQ(Walls::left_margin, 1);
  EXPECT_EQ(Walls::top_margin, 1);
  EXPECT_EQ(Walls::right_margin, 0);
  EXPECT_EQ(Walls::bottom_margin, 1);
}

TEST(GridTest, IndexAddsTheMargins) {
  SetSize(5, 5);  // the playable area, so the stride is 5 + 1 + 0
  EXPECT_EQ(H, 5);
  EXPECT_EQ(W, 5);
  EXPECT_EQ(Board::Stride(), 6);
  EXPECT_EQ(Board::Rows(), 7);

  EXPECT_EQ(Board::Index(0, 0), Board::top_margin * Board::Stride() + Board::left_margin);
  EXPECT_EQ(Board::Index(2, 3), (2 + 1) * 6 + (3 + 1));
  EXPECT_EQ(Board::Index(0, 0), Walls::Index(0, 0)) << "the two have to agree";
  EXPECT_EQ(Board::Index(4, 4), Walls::Index(4, 4));
}

TEST(GridTest, FromIndexInvertsIndex) {
  SetSize(5, 4);
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      EXPECT_EQ(Board::FromIndex(Board::Index(y, x)), std::make_pair(y, x));
      EXPECT_EQ(Walls::FromIndex(Walls::Index(y, x)), std::make_pair(y, x));
    }
  }
  EXPECT_EQ(Board::FromIndex(Board::Next(Ix(0, 0), UP)), std::make_pair(-1, 0));
  EXPECT_EQ(Board::FromIndex(Board::Next(Ix(0, 0), LEFT)), std::make_pair(0, -1));
}

TEST(GridTest, DeltaFollowsDyAndDx) {
  SetSize(5, 5);
  EXPECT_EQ(Board::Delta(UP), -Board::Stride());
  EXPECT_EQ(Board::Delta(DOWN), Board::Stride());
  EXPECT_EQ(Board::Delta(LEFT), -1);
  EXPECT_EQ(Board::Delta(RIGHT), 1);
  for (int dir = 0; dir < 4; dir++) EXPECT_EQ(Board::Delta(dir), -Board::Delta(dir ^ 2)) << dir;
}

TEST(GridTest, NextTakesAStepOrJustTheStep) {
  SetSize(5, 5);
  const int index = Ix(3, 2);
  EXPECT_EQ(Board::Next(UP), -Board::Stride());
  EXPECT_EQ(Board::Next(index, UP), Ix(2, 2));
  EXPECT_EQ(Board::Next(index, DOWN), Ix(4, 2));
  EXPECT_EQ(Board::Next(index, LEFT), Ix(3, 1));
  EXPECT_EQ(Board::Next(index, RIGHT), Ix(3, 3));
  EXPECT_EQ(index + Board::Next(RIGHT), Board::Next(index, RIGHT));
}

TEST(GridTest, InitSeparatesTheAreaFromTheMargin) {
  SetSize(3, 4);
  Board grid;
  grid.Init(0, -1);

  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) EXPECT_EQ(grid[Ix(y, x)], 0) << y << "," << x;
  }
  int inside = 0;
  for (int index = 0; index < Board::Rows() * Board::Stride(); index++) inside += grid[index] == 0;
  EXPECT_EQ(inside, H * W) << "everything else has to be margin";
}

// What right_margin == 0 buys: stepping right off the last column lands on the
// left margin of the next row, so no column needs a margin of its own.
TEST(GridTest, StepsOffTheAreaLandOnAMargin) {
  SetSize(3, 4);
  Board grid;
  grid.Init(0, -1);

  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      for (int dir = 0; dir < 4; dir++) {
        const int next = Board::Next(Ix(y, x), dir);
        ASSERT_GE(next, 0) << y << "," << x << " dir " << dir;
        ASSERT_LT(next, Board::Rows() * Board::Stride()) << y << "," << x << " dir " << dir;
      }
    }
  }

  const int last = Ix(H - 1, W - 1);
  EXPECT_EQ(Board::FromIndex(Board::Next(last, RIGHT)), std::make_pair(H, -1));
  EXPECT_EQ(grid[Board::Next(last, RIGHT)], -1);
  EXPECT_EQ(grid[Board::Next(Ix(0, 0), UP)], -1);
  EXPECT_EQ(grid[Board::Next(Ix(0, 0), LEFT)], -1);
}

// With SIZE as documented, (H + 2) * (W + 1) + 1, the 8 cells around every cell are in the array,
// and those off the area hold the margin: the lower right of the last cell is the one past it.
TEST(GridTest, DiagonalStepsOffTheAreaLandOnAMargin) {
  SetSize(3, 4);
  constexpr int kExact = (3 + 2) * (4 + 1) + 1;
  using Exact = Grid<int, kExact>;
  Exact grid;
  grid.data.fill(7);
  grid.Init(0, -1);

  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
          const int next = Exact::Index(y, x) + i * Exact::Stride() + j;
          ASSERT_GE(next, 0);
          ASSERT_LT(next, kExact);
          const bool inside = 0 <= y + i && y + i < H && 0 <= x + j && x + j < W;
          ASSERT_EQ(grid[next], inside ? 0 : -1) << y << "," << x << " " << i << "," << j;
        }
      }
    }
  }
  EXPECT_EQ(Exact::Index(H - 1, W - 1) + Exact::Stride() + 1, kExact - 1);
}

TEST(GridTest, CellsAreWritableThroughTheIndex) {
  SetSize(2, 3);
  Board grid;
  grid.Init(0, -1);
  grid[Ix(1, 2)] = 42;
  EXPECT_EQ(grid[Ix(1, 2)], 42);

  int visited = 0;
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      visited++;
      EXPECT_NE(grid[Ix(y, x)], -1);
    }
  }
  EXPECT_EQ(visited, 6);
}

// Grid knows nothing about walls, so ForNext hands over all four neighbours and
// the caller tells them apart by the margin value.
TEST(GridTest, ForNextVisitsAllFourNeighbours) {
  SetSize(3, 3);
  Board grid;
  grid.Init(0, -1);

  std::vector<std::pair<int, int>> seen;
  grid.ForNext(Ix(1, 1), [&](int next, int dir) { seen.push_back({next, dir}); });
  std::sort(seen.begin(), seen.end());
  EXPECT_EQ(seen, (std::vector<std::pair<int, int>>{
                      {Ix(0, 1), UP}, {Ix(1, 0), LEFT}, {Ix(1, 2), RIGHT}, {Ix(2, 1), DOWN}}));

  int inside = 0, margin = 0;
  grid.ForNext(Ix(0, 0), [&](int next, int dir) {
    EXPECT_EQ(next, Board::Next(Ix(0, 0), dir));
    if (grid[next] == -1) margin++; else inside++;
  });
  EXPECT_EQ(inside, 2) << "right and down";
  EXPECT_EQ(margin, 2) << "up and left leave the area";
}

TEST(GridTest, ReadFillsTheAreaOnly) {
  SetSize(2, 3);
  Board grid;
  grid.Init(0, -1);
  CinInput input("0 1 2\n3 4 5\n");
  grid.Read();
  for (int y = 0; y < 2; y++) {
    for (int x = 0; x < 3; x++) EXPECT_EQ(grid[Ix(y, x)], y * 3 + x) << y << "," << x;
  }
  EXPECT_EQ(grid[Board::Next(Ix(0, 0), UP)], -1);
}

TEST(WallTest, InitWallsTheBorderAndNothingElse) {
  SetSize(3, 4);
  Walls wall;
  wall.Init();

  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      const int index = Ix(y, x);
      EXPECT_EQ(wall.HasWall(index, UP), y == 0) << y << "," << x;
      EXPECT_EQ(wall.HasWall(index, DOWN), y == H - 1) << y << "," << x;
      EXPECT_EQ(wall.HasWall(index, LEFT), x == 0) << y << "," << x;
      EXPECT_EQ(wall.HasWall(index, RIGHT), x == W - 1) << y << "," << x;
    }
  }
}

// The storage is the passable directions, so CanMove is the raw bit and
// HasWall is its negation. The two have to stay each other's opposite.
TEST(WallTest, CanMoveIsTheStoredBit) {
  SetSize(3, 4);
  Walls wall;
  wall.Init();
  wall.AddWall(Ix(1, 1), RIGHT);

  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      const int index = Ix(y, x);
      for (int dir = 0; dir < 4; dir++) {
        ASSERT_EQ(wall.CanMove(index, dir), !wall.HasWall(index, dir)) << y << "," << x << " " << dir;
        ASSERT_EQ(wall.CanMove(index, dir), bool(wall.can_move[index] >> dir & 1));
      }
    }
  }
  EXPECT_FALSE(wall.CanMove(Ix(1, 1), RIGHT));
  EXPECT_FALSE(wall.CanMove(Ix(1, 2), LEFT));
  EXPECT_TRUE(wall.CanMove(Ix(1, 1), DOWN));
  EXPECT_EQ(wall.can_move[Ix(0, 0)], 0b0011) << "the top left cell can only go right and down";
}

TEST(WallTest, MarginCellsAreClosed) {
  SetSize(3, 3);
  Walls wall;
  wall.Init();
  EXPECT_EQ(wall.can_move[Walls::Next(Ix(0, 0), UP)], 0) << "a margin cell leads nowhere";
  EXPECT_EQ(wall.can_move[Walls::Next(Ix(0, 0), LEFT)], 0);
  EXPECT_EQ(wall.can_move[Walls::Next(Ix(H - 1, W - 1), RIGHT)], 0);
}

TEST(WallTest, AddAndRemoveTouchBothSides) {
  SetSize(3, 4);
  Walls wall;
  wall.Init();
  const int a = Ix(1, 1);
  const int b = Ix(1, 2);

  wall.AddWall(a, RIGHT);
  EXPECT_TRUE(wall.HasWall(a, RIGHT));
  EXPECT_TRUE(wall.HasWall(b, LEFT));

  wall.RemoveWall(a, RIGHT);
  EXPECT_FALSE(wall.HasWall(a, RIGHT));
  EXPECT_FALSE(wall.HasWall(b, LEFT));
}

TEST(WallTest, ForNextVisitsTheOpenNeighbours) {
  SetSize(3, 3);
  Walls wall;
  wall.Init();
  const int centre = Ix(1, 1);
  wall.AddWall(centre, RIGHT);

  std::vector<std::pair<int, int>> seen;
  wall.ForNext(centre, [&](int next, int dir) { seen.push_back({next, dir}); });
  std::sort(seen.begin(), seen.end());
  EXPECT_EQ(seen, (std::vector<std::pair<int, int>>{
                      {Ix(0, 1), UP}, {Ix(1, 0), LEFT}, {Ix(2, 1), DOWN}}));

  seen.clear();
  wall.ForNext(Ix(0, 0), [&](int next, int dir) { seen.push_back({next, dir}); });
  std::sort(seen.begin(), seen.end());
  EXPECT_EQ(seen, (std::vector<std::pair<int, int>>{{Ix(0, 1), RIGHT}, {Ix(1, 0), DOWN}}));
}

TEST(WallTest, ForNextNeverLeavesTheArea) {
  SetSize(6, 5);
  Walls wall;
  wall.Init();
  std::mt19937 rng(1);
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      if (x + 1 < W && std::uniform_int_distribution<int>(0, 2)(rng) == 0) {
        wall.AddWall(Ix(y, x), RIGHT);
      }
      if (y + 1 < H && std::uniform_int_distribution<int>(0, 2)(rng) == 0) {
        wall.AddWall(Ix(y, x), DOWN);
      }
    }
  }

  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      wall.ForNext(Ix(y, x), [&](int next, int dir) {
        ASSERT_EQ(next, Walls::Next(Ix(y, x), dir)) << "the direction has to match the index";
        ASSERT_TRUE(wall.CanMove(Ix(y, x), dir));
        const auto [ny, nx] = Walls::FromIndex(next);
        ASSERT_GE(ny, 0);
        ASSERT_LT(ny, H);
        ASSERT_GE(nx, 0);
        ASSERT_LT(nx, W);
      });
    }
  }
}

// The wall block of an AtCoder grid: one line per row for the walls between
// horizontal neighbours, then one line per row gap for the vertical ones.
TEST(WallTest, ReadParsesTheAtCoderFormat) {
  SetSize(3, 3);
  Walls wall;
  wall.Init();
  CinInput input(
      "10\n"
      "01\n"
      "00\n"
      "010\n"
      "001\n");
  wall.Read();

  EXPECT_TRUE(wall.HasWall(Ix(0, 0), RIGHT));
  EXPECT_TRUE(wall.HasWall(Ix(0, 1), LEFT));
  EXPECT_TRUE(wall.HasWall(Ix(1, 1), RIGHT));
  EXPECT_TRUE(wall.HasWall(Ix(0, 1), DOWN));
  EXPECT_TRUE(wall.HasWall(Ix(1, 1), UP));
  EXPECT_TRUE(wall.HasWall(Ix(1, 2), DOWN));

  EXPECT_FALSE(wall.HasWall(Ix(0, 1), RIGHT));
  EXPECT_FALSE(wall.HasWall(Ix(1, 0), RIGHT));
  EXPECT_FALSE(wall.HasWall(Ix(2, 0), RIGHT));
  EXPECT_FALSE(wall.HasWall(Ix(0, 0), DOWN));
  EXPECT_FALSE(wall.HasWall(Ix(1, 0), DOWN));
}

// Only the walls between two cells of the rectangle count; the ones the
// rectangle merely touches from the outside do not.
TEST(WallTest, CountWallIgnoresTheOutsideBorder) {
  SetSize(3, 3);
  Walls wall;
  wall.Init();
  wall.BuildWallPrefixSum();
  EXPECT_EQ(wall.CountWall(0, 0, H, W), 0);

  wall.AddWall(Ix(0, 0), RIGHT);
  wall.BuildWallPrefixSum();
  EXPECT_EQ(wall.CountWall(0, 0, 3, 3), 1);
  EXPECT_EQ(wall.CountWall(0, 0, 1, 2), 1);
  EXPECT_EQ(wall.CountWall(0, 1, 1, 3), 0) << "the wall is on the left edge of this rectangle";
  EXPECT_EQ(wall.CountWall(1, 0, 3, 3), 0) << "the wall is above this rectangle";
}

TEST(WallTest, CountWallHandlesThinRectangles) {
  SetSize(3, 3);
  Walls wall;
  wall.Init();
  wall.AddWall(Ix(0, 0), DOWN);
  wall.BuildWallPrefixSum();

  EXPECT_EQ(wall.CountWall(0, 0, 1, 1), 0) << "a single cell has no inside";
  EXPECT_EQ(wall.CountWall(0, 0, 2, 1), 1) << "one column, two rows";
  EXPECT_EQ(wall.CountWall(0, 0, 1, 3), 0) << "one row, so no vertical pair";
}

TEST(WallTest, CountWallCountsEveryWallInside) {
  SetSize(3, 3);
  Walls wall;
  wall.Init();
  wall.AddWall(Ix(0, 0), RIGHT);
  wall.AddWall(Ix(1, 1), RIGHT);
  wall.AddWall(Ix(0, 0), DOWN);
  wall.BuildWallPrefixSum();
  EXPECT_EQ(wall.CountWall(0, 0, 3, 3), 3);
  EXPECT_EQ(wall.CountWall(0, 0, 2, 2), 2);
}

// A change of the walls marks the prefix sums, and the next CountWall rebuilds them.
TEST(WallTest, CountWallRebuildsAfterAChange) {
  SetSize(3, 3);
  Walls wall;
  wall.Init();
  ASSERT_EQ(wall.CountWall(0, 0, 3, 3), 0);
  EXPECT_FALSE(wall.sum_dirty);

  wall.AddWall(Ix(1, 1), RIGHT);
  EXPECT_TRUE(wall.sum_dirty);
  EXPECT_EQ(wall.CountWall(0, 0, 3, 3), 1);
  EXPECT_FALSE(wall.sum_dirty);

  wall.RemoveWall(Ix(1, 1), RIGHT);
  EXPECT_TRUE(wall.sum_dirty);
  EXPECT_EQ(wall.CountWall(0, 0, 3, 3), 0);
}

// The right of the last column is the left margin of the next row, so a wall removed there would
// join the two edges of the grid.
TEST(WallDeathTest, RemoveWallKeepsTheBorder) {
  SetSize(3, 4);
  Walls wall;
  wall.Init();
  EXPECT_DEATH(wall.RemoveWall(Ix(0, W - 1), RIGHT), "");
  EXPECT_DEATH(wall.RemoveWall(Ix(1, 0), LEFT), "");
  EXPECT_DEATH(wall.RemoveWall(Ix(0, 2), UP), "");
  EXPECT_DEATH(wall.RemoveWall(Ix(H - 1, 2), DOWN), "");

  wall.AddWall(Ix(1, 1), DOWN);
  wall.RemoveWall(Ix(1, 1), DOWN);
  EXPECT_TRUE(wall.CanMove(Ix(1, 1), DOWN));
  EXPECT_TRUE(wall.CanMove(Ix(2, 1), UP));
}

TEST(WallTest, CountWallMatchesABruteForceScan) {
  for (uint32_t seed = 1; seed <= 30; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    std::mt19937 rng(seed);
    const int rows = std::uniform_int_distribution<int>(1, 8)(rng);
    const int cols = std::uniform_int_distribution<int>(1, 8)(rng);
    SetSize(rows, cols);

    Walls wall;
    wall.Init();
    for (int y = 0; y < rows; y++) {
      for (int x = 0; x < cols; x++) {
        if (x + 1 < cols && std::uniform_int_distribution<int>(0, 4)(rng) == 0) {
          wall.AddWall(Ix(y, x), RIGHT);
        }
        if (y + 1 < rows && std::uniform_int_distribution<int>(0, 4)(rng) == 0) {
          wall.AddWall(Ix(y, x), DOWN);
        }
      }
    }

    wall.BuildWallPrefixSum();

    auto brute = [&](int top, int left, int bottom, int right) {
      int total = 0;
      for (int y = top; y < bottom; y++) {
        for (int x = left; x < right; x++) {
          if (x + 1 < right && wall.HasWall(Ix(y, x), RIGHT)) total++;
          if (y + 1 < bottom && wall.HasWall(Ix(y, x), DOWN)) total++;
        }
      }
      return total;
    };

    for (int top = 0; top < rows; top++) {
      for (int bottom = top + 1; bottom <= rows; bottom++) {
        for (int left = 0; left < cols; left++) {
          for (int right = left + 1; right <= cols; right++) {
            ASSERT_EQ(wall.CountWall(top, left, bottom, right), brute(top, left, bottom, right))
                << top << "," << left << " - " << bottom << "," << right;
          }
        }
      }
    }
  }
}

TEST(WallTest, DumpDrawsTheMazeWithTheGrid) {
  SetSize(2, 2);
  Board grid;
  Walls wall;
  grid.Init(0, -1);
  wall.Init();
  CinInput input("0 1\n2 3\n");
  grid.Read();
  wall.AddWall(Ix(0, 0), RIGHT);

  std::ostringstream os;
  wall.Dump(os, grid, 2);
  EXPECT_EQ(os.str(),
            "+--+--+\n"
            "| 0| 1|\n"
            "+  +  +\n"
            "| 2  3|\n"
            "+--+--+\n");
}

TEST(WallTest, DumpDrawsTheMaze) {
  SetSize(1, 1);
  Walls wall;
  wall.Init();
  std::ostringstream one;
  wall.Dump(one);
  EXPECT_EQ(one.str(),
            "+-+\n"
            "| |\n"
            "+-+\n");

  SetSize(2, 2);
  wall.Init();
  wall.AddWall(Ix(0, 0), RIGHT);
  std::ostringstream two;
  wall.Dump(two);
  EXPECT_EQ(two.str(),
            "+-+-+\n"
            "| | |\n"
            "+ + +\n"
            "|   |\n"
            "+-+-+\n");
}

// A grid and its walls side by side, the way a solver holds them.
TEST(GridTest, GridAndWallShareTheIndexSpace) {
  SetSize(3, 3);
  Board grid;
  Walls wall;
  grid.Init(0, -1);
  wall.Init();

  CinInput input(
      "0 1 2\n3 4 5\n6 7 8\n"
      "10\n"
      "00\n"
      "00\n"
      "000\n"
      "000\n");
  grid.Read();
  wall.Read();

  std::vector<int> seen;
  wall.ForNext(Ix(0, 0), [&](int next, int) { seen.push_back(grid[next]); });
  std::sort(seen.begin(), seen.end());
  EXPECT_EQ(seen, std::vector<int>({3})) << "the wall to the right blocks card 1";
}

TEST(BitBoardTest, SetGetAndReset) {
  SetSize(4, 5);
  Bits board;
  EXPECT_FALSE(board.Any());
  EXPECT_EQ(board.Count(), 0);

  board.Set(Ix(2, 3));
  EXPECT_TRUE(board.Get(Ix(2, 3)));
  EXPECT_FALSE(board.Get(Ix(2, 2)));
  EXPECT_TRUE(board.Any());
  EXPECT_EQ(board.Count(), 1);

  board.Flip(Ix(1, 1));
  EXPECT_TRUE(board.Get(Ix(1, 1)));
  board.Flip(Ix(1, 1));
  EXPECT_FALSE(board.Get(Ix(1, 1)));

  board.Reset(Ix(2, 3));
  EXPECT_FALSE(board.Any());
  EXPECT_EQ(board.Count(), 0);
}

TEST(BitBoardTest, AreaCoversExactlyTheCells) {
  SetSize(4, 5);
  const Bits area = Bits::Area();
  EXPECT_EQ(area.Count(), H * W);
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) EXPECT_TRUE(area.Get(Ix(y, x))) << y << "," << x;
  }
  int visited = 0;
  area.ForEach([&](int index) {
    const auto [y, x] = Bits::FromIndex(index);
    EXPECT_TRUE(0 <= y && y < H && 0 <= x && x < W);
    visited++;
  });
  EXPECT_EQ(visited, H * W);
}

TEST(BitBoardTest, BooleanOperations) {
  SetSize(3, 3);
  Bits a, b;
  a.Set(Ix(0, 0));
  a.Set(Ix(1, 1));
  b.Set(Ix(1, 1));
  b.Set(Ix(2, 2));

  EXPECT_EQ((a | b).Count(), 3);
  EXPECT_EQ((a & b).Count(), 1);
  EXPECT_EQ((a ^ b).Count(), 2);
  EXPECT_EQ(a.AndNot(b).Count(), 1);
  EXPECT_TRUE(a.AndNot(b).Get(Ix(0, 0)));
  EXPECT_FALSE(a.AndNot(b).Get(Ix(1, 1)));
  EXPECT_TRUE(a == a);
  EXPECT_FALSE(a == b);
}

// Shifting the whole board by Delta(dir) bits moves every cell one step, which
// is the reason the bit position is the same flat index the grid uses.
TEST(BitBoardTest, ShiftMovesEveryCellOneStep) {
  SetSize(5, 6);
  const Bits area = Bits::Area();
  std::mt19937 rng(1);

  for (uint32_t round = 0; round < 20; round++) {
    Bits board;
    std::vector<std::pair<int, int>> cells;
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        if (std::uniform_int_distribution<int>(0, 2)(rng) == 0) {
          board.Set(Ix(y, x));
          cells.push_back({y, x});
        }
      }
    }

    for (int dir = 0; dir < 4; dir++) {
      Bits expected;
      for (const auto& [y, x] : cells) {
        const int ny = y + dy[dir], nx = x + dx[dir];
        if (0 <= ny && ny < H && 0 <= nx && nx < W) expected.Set(Ix(ny, nx));
      }
      ASSERT_TRUE((board.Shift(dir) & area) == expected) << "round " << round << " dir " << dir;
    }
  }
}

// The margin is what keeps a shift from wrapping onto the next row.
TEST(BitBoardTest, ShiftDoesNotWrapAcrossRows) {
  SetSize(4, 5);
  const Bits area = Bits::Area();

  Bits right_edge;
  for (int y = 0; y < H; y++) right_edge.Set(Ix(y, W - 1));
  EXPECT_EQ((right_edge.Shift(RIGHT) & area).Count(), 0) << "it landed back inside the grid";

  Bits left_edge;
  for (int y = 0; y < H; y++) left_edge.Set(Ix(y, 0));
  EXPECT_EQ((left_edge.Shift(LEFT) & area).Count(), 0);

  Bits top_edge;
  for (int x = 0; x < W; x++) top_edge.Set(Ix(0, x));
  EXPECT_EQ((top_edge.Shift(UP) & area).Count(), 0);
}

TEST(BitBoardTest, ExpandIsTheFourNeighbours) {
  SetSize(5, 5);
  const Bits area = Bits::Area();
  Bits board;
  board.Set(Ix(2, 2));

  const Bits grown = board.Expand() & area;
  EXPECT_EQ(grown.Count(), 4);
  EXPECT_TRUE(grown.Get(Ix(1, 2)));
  EXPECT_TRUE(grown.Get(Ix(3, 2)));
  EXPECT_TRUE(grown.Get(Ix(2, 1)));
  EXPECT_TRUE(grown.Get(Ix(2, 3)));
  EXPECT_FALSE(grown.Get(Ix(2, 2)));
}

template <typename B>
std::vector<int> ShiftedCells(int dir, const std::vector<std::pair<int, int>>& cells) {
  B board;
  for (const auto& [y, x] : cells) board.Set(B::Index(y, x));
  const B shifted = board.Shift(dir) & B::Area();
  std::vector<int> out;
  shifted.ForEach([&](int index) {
    const auto [y, x] = B::FromIndex(index);
    out.push_back(y * 100 + x);
  });
  std::sort(out.begin(), out.end());
  return out;
}

// The same board in four word sizes has to behave identically, including the
// case where a single word holds every row of the board.
TEST(BitBoardTest, WordSizeDoesNotChangeTheAnswer) {
  SetSize(5, 5);
  EXPECT_EQ(Packed::WORDS, 1) << "5 x 5 plus the margins has to fit in one __int128";
  EXPECT_GT(Bits32::WORDS, 1);
  EXPECT_GT(Bits::WORDS, 1);

  std::mt19937 rng(7);
  std::vector<std::pair<int, int>> cells;
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      if (std::uniform_int_distribution<int>(0, 1)(rng) == 0) cells.push_back({y, x});
    }
  }

  for (int dir = 0; dir < 4; dir++) {
    const std::vector<int> expected = ShiftedCells<Packed>(dir, cells);
    EXPECT_EQ(ShiftedCells<Bits>(dir, cells), expected) << "uint64, dir " << dir;
    EXPECT_EQ(ShiftedCells<Bits32>(dir, cells), expected) << "uint32, dir " << dir;
    EXPECT_EQ(ShiftedCells<Bits128>(dir, cells), expected) << "__int128, dir " << dir;
  }
}

// A shift by a whole row crosses word boundaries, so a narrow word is the case
// that exercises the carry between words.
TEST(BitBoardTest, ShiftCarriesAcrossWords) {
  SetSize(20, 20);
  EXPECT_GT(Bits32::WORDS, 4);
  const Bits32 area = Bits32::Area();

  Bits32 board;
  for (int y = 0; y < H; y++) board.Set(Bits32::Index(y, y));
  const Bits32 moved = board.Shift(DOWN) & area;
  EXPECT_EQ(moved.Count(), H - 1);
  for (int y = 0; y + 1 < H; y++) {
    EXPECT_TRUE(moved.Get(Bits32::Index(y + 1, y))) << y;
  }
}

// Reachable and Distance against a plain queue based search on random mazes.
TEST(BitBoardTest, ReachableAndDistanceMatchABreadthFirstSearch) {
  for (uint32_t seed = 1; seed <= 30; seed++) {
    SCOPED_TRACE("seed " + std::to_string(seed));
    std::mt19937 rng(seed);
    SetSize(std::uniform_int_distribution<int>(1, 12)(rng),
            std::uniform_int_distribution<int>(1, 12)(rng));

    std::vector<std::vector<bool>> open(H, std::vector<bool>(W, true));
    Bits passable = Bits::Area();
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        if ((y || x) && std::uniform_int_distribution<int>(0, 3)(rng) == 0) {
          open[y][x] = false;
          passable.Reset(Ix(y, x));
        }
      }
    }

    std::vector<std::vector<int>> dist(H, std::vector<int>(W, -1));
    std::vector<std::pair<int, int>> queue(1, {0, 0});
    dist[0][0] = 0;
    for (size_t head = 0; head < queue.size(); head++) {
      const auto [y, x] = queue[head];
      for (int dir = 0; dir < 4; dir++) {
        const int ny = y + dy[dir], nx = x + dx[dir];
        if (ny < 0 || ny >= H || nx < 0 || nx >= W) continue;
        if (!open[ny][nx] || dist[ny][nx] >= 0) continue;
        dist[ny][nx] = dist[y][x] + 1;
        queue.push_back({ny, nx});
      }
    }

    const Bits reached = passable.Reachable(Ix(0, 0));
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        ASSERT_EQ(reached.Get(Ix(y, x)), dist[y][x] >= 0) << "reachable at " << y << "," << x;
        ASSERT_EQ(passable.Distance(Ix(0, 0), Ix(y, x)), dist[y][x])
            << "distance to " << y << "," << x;
      }
    }
  }
}

TEST(BitBoardTest, DistanceWalksAroundAWall) {
  //  . . .
  //  # # .
  //  . . .
  SetSize(3, 3);
  Bits passable = Bits::Area();
  passable.Reset(Ix(1, 0));
  passable.Reset(Ix(1, 1));

  EXPECT_EQ(passable.Distance(Ix(0, 0), Ix(0, 0)), 0);
  EXPECT_EQ(passable.Distance(Ix(0, 0), Ix(0, 2)), 2);
  EXPECT_EQ(passable.Distance(Ix(0, 0), Ix(2, 0)), 6) << "down the right hand side and back";
  EXPECT_EQ(passable.Reachable(Ix(0, 0)).Count(), 7);
}

TEST(BitBoardTest, DistanceIsMinusOneWhenThereIsNoPath) {
  SetSize(3, 3);
  Bits passable = Bits::Area();
  for (int x = 0; x < W; x++) passable.Reset(Ix(1, x));

  EXPECT_EQ(passable.Distance(Ix(0, 0), Ix(2, 2)), -1);
  EXPECT_EQ(passable.Reachable(Ix(0, 0)).Count(), 3);

  EXPECT_EQ(passable.Distance(Ix(0, 0), Ix(1, 1)), -1) << "the destination is not passable";
  EXPECT_EQ(passable.Distance(Ix(1, 1), Ix(0, 0)), -1) << "the source is not passable";
  EXPECT_EQ(passable.Reachable(Ix(1, 1)).Count(), 0);
}

// A single __int128 word wide enough that the board reaches past bit 64, which
// is where a 64 bit only popcount or trailing zero count would go wrong.
TEST(BitBoardTest, OneWordBoardSpansTheUpperHalf) {
  SetSize(9, 9);
  ASSERT_EQ(Packed::WORDS, 1);
  ASSERT_GT(Packed::Index(H - 1, W - 1), 64) << "the board has to reach the upper half";

  const Packed area = Packed::Area();
  EXPECT_EQ(area.Count(), H * W);

  std::vector<int> seen;
  area.ForEach([&](int index) { seen.push_back(index); });
  std::vector<int> expected;
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) expected.push_back(Packed::Index(y, x));
  }
  std::sort(seen.begin(), seen.end());
  std::sort(expected.begin(), expected.end());
  EXPECT_EQ(seen, expected) << "ForEach has to report the index of every set bit";
  EXPECT_GT(std::count_if(seen.begin(), seen.end(), [](int i) { return i >= 64; }), 0);

  Packed one;
  one.Set(Packed::Index(H - 1, W - 1));
  EXPECT_EQ(one.Count(), 1);
  EXPECT_EQ((one.Shift(LEFT) & area).Count(), 1);
  EXPECT_TRUE((one.Shift(LEFT) & area).Get(Packed::Index(H - 1, W - 2)));
}

TEST(BitBoardTest, DumpDrawsTheCells) {
  SetSize(2, 3);
  Bits board;
  board.Set(Ix(0, 1));
  board.Set(Ix(1, 2));
  std::ostringstream os;
  board.Dump(os);
  EXPECT_EQ(os.str(),
            ".#.\n"
            "..#\n");
}

}  // namespace
