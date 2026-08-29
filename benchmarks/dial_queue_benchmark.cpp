#include <benchmark/benchmark.h>

// The snippets rely on the prelude of main.cpp for the standard headers.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <memory>
#include <queue>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "snippets/shortest_path.h"

namespace {

constexpr uint32_t kNumBuckets = 8;  // must exceed the largest edge weight
constexpr uint32_t kCapacity = 1 << 18;

// The shape DialQueue replaced: one shared pool of slots, chained per bucket,
// with popped slots recycled through a free list. Memory is NUM_BUCKETS + a
// pool of CAPACITY, and CAPACITY bounds the entries alive at once rather than
// what a single bucket holds.
template <typename T, uint32_t NUM_BUCKETS, uint32_t CAPACITY>
class LinkedPoolQueue {
public:
  static_assert(std::has_single_bit(NUM_BUCKETS));
  static constexpr uint32_t MASK = NUM_BUCKETS - 1;

  std::array<int, NUM_BUCKETS> head;
  std::array<int, CAPACITY> link;
  std::array<T, CAPACITY> value;
  uint32_t key = 0;
  int used = 0, free_head = -1, count = 0;

  LinkedPoolQueue() { head.fill(-1); }

  inline bool empty() const { return count == 0; }
  inline int size() const { return count; }

  inline void clear() {
    if (count > 0) head.fill(-1);
    key = 0;
    used = 0;
    free_head = -1;
    count = 0;
  }

  inline void push(uint32_t k, const T& v) {
    assert(k - key < NUM_BUCKETS);
    int i = free_head;
    if (i < 0) {
      assert(used < (int)CAPACITY);
      i = used++;
    } else {
      free_head = link[i];
    }
    value[i] = v;
    uint32_t b = k & MASK;
    link[i] = head[b];
    head[b] = i;
    count++;
  }

  inline std::pair<uint32_t, T> pop() {
    assert(!empty());
    while (head[key & MASK] < 0) key++;
    uint32_t b = key & MASK;
    int i = head[b];
    head[b] = link[i];
    link[i] = free_head;
    free_head = i;
    count--;
    return {key, value[i]};
  }
};

// A grid where every edge weight is drawn from [1, max_weight]. Neighbours are
// stored flat so that the graph itself is not what the benchmark measures.
struct Grid {
  int height, width, vertices;
  std::vector<int> neighbour;    // 4 per vertex, -1 when off the grid
  std::vector<uint32_t> weight;  // 4 per vertex

  Grid(int height, int width, uint32_t max_weight, uint32_t seed)
      : height(height), width(width), vertices(height * width) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<uint32_t> dist(1, max_weight);
    neighbour.assign(vertices * 4, -1);
    weight.assign(vertices * 4, 0);
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};
    for (int r = 0; r < height; r++) {
      for (int c = 0; c < width; c++) {
        for (int d = 0; d < 4; d++) {
          const int nr = r + dr[d], nc = c + dc[d];
          if (nr < 0 || nr >= height || nc < 0 || nc >= width) continue;
          const int index = (r * width + c) * 4 + d;
          neighbour[index] = nr * width + nc;
          weight[index] = dist(rng);
        }
      }
    }
  }
};

constexpr uint32_t kInf = UINT32_MAX;

// One Dijkstra run over the grid, parameterised by the queue. Every variant
// runs exactly the same relaxations, so only the queue differs.
template <typename Q>
uint64_t RunDijkstra(const Grid& grid, Q& queue, std::vector<uint32_t>& dist) {
  std::fill(dist.begin(), dist.end(), kInf);
  dist[0] = 0;
  queue.push(0, 0);
  uint64_t checksum = 0;

  while (!queue.empty()) {
    auto [d, u] = queue.pop();
    if (d > dist[u]) continue;  // stale entry
    checksum += d;
    for (int i = u * 4; i < u * 4 + 4; i++) {
      const int v = grid.neighbour[i];
      if (v < 0) continue;
      const uint32_t next = d + grid.weight[i];
      if (next < dist[v]) {
        dist[v] = next;
        queue.push(next, v);
      }
    }
  }
  return checksum;
}

void BM_LinkedPool(benchmark::State& state) {
  const Grid grid(state.range(0), state.range(0), state.range(1), 20260821);
  auto queue = std::make_unique<LinkedPoolQueue<int, kNumBuckets, kCapacity>>();
  std::vector<uint32_t> dist(grid.vertices);

  for (auto _ : state) {
    queue->clear();
    benchmark::DoNotOptimize(RunDijkstra(grid, *queue, dist));
  }
  state.SetItemsProcessed(state.iterations() * grid.vertices);
}

void BM_DialQueue(benchmark::State& state) {
  const Grid grid(state.range(0), state.range(0), state.range(1), 20260821);
  auto queue = std::make_unique<DialQueue<int, kNumBuckets, kCapacity>>();
  std::vector<uint32_t> dist(grid.vertices);

  for (auto _ : state) {
    queue->clear();
    benchmark::DoNotOptimize(RunDijkstra(grid, *queue, dist));
  }
  state.SetItemsProcessed(state.iterations() * grid.vertices);
}

// std::priority_queue with the same interface, for scale.
class HeapQueue {
public:
  std::priority_queue<std::pair<uint32_t, int>, std::vector<std::pair<uint32_t, int>>,
                      std::greater<>>
      heap;

  inline bool empty() const { return heap.empty(); }
  inline void push(uint32_t k, int v) { heap.push({k, v}); }
  inline std::pair<uint32_t, int> pop() {
    const auto top = heap.top();
    heap.pop();
    return top;
  }
};

void BM_PriorityQueue(benchmark::State& state) {
  const Grid grid(state.range(0), state.range(0), state.range(1), 20260821);
  HeapQueue queue;
  std::vector<uint32_t> dist(grid.vertices);

  for (auto _ : state) {
    benchmark::DoNotOptimize(RunDijkstra(grid, queue, dist));
  }
  state.SetItemsProcessed(state.iterations() * grid.vertices);
}

// side is the grid edge length, so the graph has side^2 vertices; `weight` is
// the largest edge weight, which sets how many entries pile up per bucket.
int RegisterAll() {
  for (int64_t side : {64, 256}) {
    for (int64_t weight : {1, 7}) {
      auto add = [&](const std::string& name, void (*fn)(benchmark::State&)) {
        benchmark::RegisterBenchmark(name, fn)->Args({side, weight})->ArgNames({"side", "weight"});
      };
      add("DialQueue", BM_DialQueue);
      add("LinkedPool", BM_LinkedPool);
      add("PriorityQueue", BM_PriorityQueue);
    }
  }
  return 0;
}

const int kRegistered = RegisterAll();

}  // namespace
