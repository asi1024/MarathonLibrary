#include <benchmark/benchmark.h>

// The snippets rely on snippets/common/prelude.h for the standard headers.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "snippets/grid/bit_board.h"
#include "snippets/grid/grid.h"
#include "snippets/grid/wall.h"

namespace {

// Big enough for a 50 x 50 board plus the margins, which is 52 * 51 + 1 = 2653.
constexpr int kSize = 2688;

using Board = Grid<int, kSize>;
using Walls = Wall<kSize>;
using Bits = BitBoard<uint64_t, kSize>;

// A maze of the size the benchmark asks for, with a quarter of the inner walls
// closed. The same maze feeds every variant.
struct Maze {
  Walls wall;
  Bits passable;
  std::vector<char> open;  // 1 = passable, on the same flat index

  Maze(int side, uint32_t seed) {
    H = W = side;
    std::mt19937 rng(seed);
    wall.Init();
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        if (x + 1 < W && std::uniform_int_distribution<int>(0, 3)(rng) == 0) {
          wall.AddWall(Walls::Index(y, x), 0);  // RIGHT
        }
        if (y + 1 < H && std::uniform_int_distribution<int>(0, 3)(rng) == 0) {
          wall.AddWall(Walls::Index(y, x), 1);  // DOWN
        }
      }
    }
    wall.BuildWallPrefixSum();

    passable = Bits::Area();
    open.assign(Walls::Rows() * Walls::Stride(), 0);
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) open[Walls::Index(y, x)] = 1;
    }
  }
};

// The shape the margins exist for: a neighbour walk with no bounds check.
uint64_t BfsForNext(const Maze& maze, std::vector<int>& dist, std::vector<int>& queue) {
  std::fill(dist.begin(), dist.end(), -1);
  queue.clear();
  const int start = Walls::Index(0, 0);
  dist[start] = 0;
  queue.push_back(start);
  uint64_t checksum = 0;
  for (size_t head = 0; head < queue.size(); head++) {
    const int u = queue[head];
    checksum += dist[u];
    maze.wall.ForNext(u, [&](int v, int) {
      if (dist[v] >= 0) return;
      dist[v] = dist[u] + 1;
      queue.push_back(v);
    });
  }
  return checksum;
}

// The same search over rows and columns, with the walls in a side table and a
// bounds check per step. This is what the flat index replaced.
uint64_t BfsRowCol(const Maze& maze, std::vector<int>& dist, std::vector<int>& queue) {
  std::fill(dist.begin(), dist.end(), -1);
  queue.clear();
  dist[Walls::Index(0, 0)] = 0;
  queue.push_back(Walls::Index(0, 0));
  uint64_t checksum = 0;
  for (size_t head = 0; head < queue.size(); head++) {
    const int u = queue[head];
    const auto [y, x] = Walls::FromIndex(u);
    checksum += dist[u];
    for (int dir = 0; dir < 4; dir++) {
      const int ny = y + dy[dir], nx = x + dx[dir];
      if (ny < 0 || ny >= H || nx < 0 || nx >= W) continue;
      if (maze.wall.HasWall(u, dir)) continue;
      const int v = Walls::Index(ny, nx);
      if (dist[v] >= 0) continue;
      dist[v] = dist[u] + 1;
      queue.push_back(v);
    }
  }
  return checksum;
}

void BM_BfsForNext(benchmark::State& state) {
  const auto maze = std::make_unique<Maze>(state.range(0), 20260827);
  std::vector<int> dist(Walls::Rows() * Walls::Stride()), queue;
  queue.reserve(dist.size());
  for (auto _ : state) benchmark::DoNotOptimize(BfsForNext(*maze, dist, queue));
  state.SetItemsProcessed(state.iterations() * H * W);
}

void BM_BfsRowCol(benchmark::State& state) {
  const auto maze = std::make_unique<Maze>(state.range(0), 20260827);
  std::vector<int> dist(Walls::Rows() * Walls::Stride()), queue;
  queue.reserve(dist.size());
  for (auto _ : state) benchmark::DoNotOptimize(BfsRowCol(*maze, dist, queue));
  state.SetItemsProcessed(state.iterations() * H * W);
}

void BM_BitBoardReachable(benchmark::State& state) {
  const auto maze = std::make_unique<Maze>(state.range(0), 20260827);
  const int start = Bits::Index(0, 0);
  for (auto _ : state) benchmark::DoNotOptimize(maze->passable.Reachable(start).Count());
  state.SetItemsProcessed(state.iterations() * H * W);
}

void BM_BitBoardDistance(benchmark::State& state) {
  const auto maze = std::make_unique<Maze>(state.range(0), 20260827);
  const int src = Bits::Index(0, 0), dest = Bits::Index(H - 1, W - 1);
  for (auto _ : state) benchmark::DoNotOptimize(maze->passable.Distance(src, dest));
  state.SetItemsProcessed(state.iterations() * H * W);
}

// Every rectangle of the board, which is what an operation search would ask.
void BM_CountWall(benchmark::State& state) {
  const auto maze = std::make_unique<Maze>(state.range(0), 20260827);
  for (auto _ : state) {
    uint64_t total = 0;
    for (int top = 0; top < H; top++) {
      for (int bottom = top + 1; bottom <= H; bottom++) {
        for (int left = 0; left < W; left++) {
          for (int right = left + 1; right <= W; right++) {
            total += maze->wall.CountWall(top, left, bottom, right) == 0;
          }
        }
      }
    }
    benchmark::DoNotOptimize(total);
  }
}

void BM_BuildWallPrefixSum(benchmark::State& state) {
  const auto maze = std::make_unique<Maze>(state.range(0), 20260827);
  for (auto _ : state) {
    maze->wall.BuildWallPrefixSum();
    benchmark::DoNotOptimize(maze->wall.right_sum[0]);
  }
}

void BM_WallInit(benchmark::State& state) {
  H = W = state.range(0);
  const auto wall = std::make_unique<Walls>();
  for (auto _ : state) {
    wall->Init();
    benchmark::DoNotOptimize(wall->can_move[0]);
  }
  state.SetItemsProcessed(state.iterations() * H * W);
}

void BM_GridInit(benchmark::State& state) {
  H = W = state.range(0);
  const auto grid = std::make_unique<Board>();
  for (auto _ : state) {
    grid->Init(0, -1);
    benchmark::DoNotOptimize((*grid)[0]);
  }
  state.SetItemsProcessed(state.iterations() * H * W);
}

int RegisterAll() {
  for (int64_t side : {20, 50}) {
    auto add = [&](const std::string& name, void (*fn)(benchmark::State&)) {
      benchmark::RegisterBenchmark(name, fn)->Arg(side)->ArgNames({"side"});
    };
    add("BfsForNext", BM_BfsForNext);
    add("BfsRowCol", BM_BfsRowCol);
    add("BitBoardReachable", BM_BitBoardReachable);
    add("BitBoardDistance", BM_BitBoardDistance);
    add("BuildWallPrefixSum", BM_BuildWallPrefixSum);
    add("WallInit", BM_WallInit);
    add("GridInit", BM_GridInit);
  }
  benchmark::RegisterBenchmark("CountWallAllRectangles", BM_CountWall)
      ->Arg(20)
      ->ArgNames({"side"});
  return 0;
}

const int kRegistered = RegisterAll();

}  // namespace
