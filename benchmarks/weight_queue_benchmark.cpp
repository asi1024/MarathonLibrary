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

using Key = uint32_t;

constexpr uint32_t kCapacity = 1 << 18;
constexpr Key kInf = UINT32_MAX;

// Weights spread far enough apart that a dial is out of the question: a bucket
// per key would be a million of them, nearly all empty and all walked.
constexpr std::array<Key, 4> kSparse = {0, 7, 1000, 1000000};

template <uint32_t K>
constexpr std::array<Key, K> DenseWeights() {
  std::array<Key, K> weights{};
  for (uint32_t i = 0; i < K; i++) weights[i] = i;
  return weights;
}

// A grid where every edge carries one of the weights, stored as an index into
// the weight table. Neighbours are flat so that walking the graph is not what
// the benchmark measures.
template <uint32_t K>
struct Grid {
  std::array<Key, K> weights;
  int vertices;
  std::vector<int> neighbour;  // 4 per vertex, -1 when off the grid
  std::vector<uint32_t> index;  // 4 per vertex, an index into weights

  Grid(const std::array<Key, K>& weights, int side, uint32_t seed)
      : weights(weights), vertices(side * side) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<uint32_t> pick(0, K - 1);
    neighbour.assign(vertices * 4, -1);
    index.assign(vertices * 4, 0);
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};
    for (int r = 0; r < side; r++) {
      for (int c = 0; c < side; c++) {
        for (int d = 0; d < 4; d++) {
          const int nr = r + dr[d], nc = c + dc[d];
          if (nr < 0 || nr >= side || nc < 0 || nc >= side) continue;
          const int slot = (r * side + c) * 4 + d;
          neighbour[slot] = nr * side + nc;
          index[slot] = pick(rng);
        }
      }
    }
  }
};

// WeightQueue derives the key of a push from the entry popped last, so it takes
// the weight index where the others take the key. The adapters below give all
// three the same interface so that one Dijkstra body drives them.
template <uint32_t K>
class MultiAdapter {
public:
  WeightQueue<int, K, kCapacity> queue;

  MultiAdapter(const std::array<Key, K>& weights) : queue(weights) {}
  inline bool empty() const { return queue.empty(); }
  inline void clear() { queue.clear(); }
  inline void push(uint32_t index, Key, int value) { queue.push(index, value); }
  inline std::pair<Key, int> pop() { return queue.pop(); }
};

// Only usable when the weights are the dense range 0..K-1, which is exactly
// what this benchmark is here to price against WeightQueue.
template <uint32_t K>
class BucketAdapter {
public:
  DialQueue<int, K, kCapacity> queue;

  BucketAdapter(const std::array<Key, K>&) {}
  inline bool empty() const { return queue.empty(); }
  inline void clear() { queue.clear(); }
  inline void push(uint32_t, Key key, int value) { queue.push(key, value); }
  inline std::pair<Key, int> pop() { return queue.pop(); }
};

// What a dial has to become to take the sparse weights: the ring must be wider
// than the largest weight, so a million-wide weight is a million buckets, and
// the drain pointer walks every key between one pop and the next. The buckets
// are chained through one pool so that a bucket costs a pointer rather than a
// whole deque; even so, clearing the ring is the memset of a 4 MB array.
template <typename T, uint32_t NUM_BUCKETS, uint32_t CAPACITY>
class DialQueue {
public:
  static_assert(std::has_single_bit(NUM_BUCKETS));
  static constexpr uint32_t MASK = NUM_BUCKETS - 1;

  std::array<int, NUM_BUCKETS> head;
  std::array<int, CAPACITY> link;
  std::array<T, CAPACITY> value;
  Key key = 0;
  int used = 0, free_head = -1, count = 0;

  DialQueue() { head.fill(-1); }

  inline bool empty() const { return count == 0; }

  inline void clear() {
    if (count > 0) head.fill(-1);
    key = 0;
    used = 0;
    free_head = -1;
    count = 0;
  }

  inline void push(Key k, const T& v) {
    assert(k - key < NUM_BUCKETS);
    int i = free_head;
    if (i < 0) {
      assert(used < (int)CAPACITY);
      i = used++;
    } else {
      free_head = link[i];
    }
    value[i] = v;
    const uint32_t b = k & MASK;
    link[i] = head[b];
    head[b] = i;
    count++;
  }

  inline std::pair<Key, T> pop() {
    assert(!empty());
    while (head[key & MASK] < 0) key++;
    const uint32_t b = key & MASK;
    const int i = head[b];
    head[b] = link[i];
    link[i] = free_head;
    free_head = i;
    count--;
    return {key, value[i]};
  }
};

// Wide enough for the sparse weights above, which is what makes the point.
template <uint32_t K>
class DialAdapter {
public:
  DialQueue<int, 1 << 20, kCapacity> queue;

  DialAdapter(const std::array<Key, K>&) {}
  inline bool empty() const { return queue.empty(); }
  inline void clear() { queue.clear(); }
  inline void push(uint32_t, Key key, int value) { queue.push(key, value); }
  inline std::pair<Key, int> pop() { return queue.pop(); }
};

template <uint32_t K>
class HeapAdapter {
public:
  std::priority_queue<std::pair<Key, int>, std::vector<std::pair<Key, int>>, std::greater<>> heap;

  HeapAdapter(const std::array<Key, K>&) {}
  inline bool empty() const { return heap.empty(); }
  inline void clear() { heap = {}; }
  inline void push(uint32_t, Key key, int value) { heap.push({key, value}); }
  inline std::pair<Key, int> pop() {
    const auto top = heap.top();
    heap.pop();
    return top;
  }
};

// One Dijkstra run over the grid, parameterised by the queue. Every variant
// runs the same relaxations, so only the queue differs.
template <uint32_t K, typename Q>
uint64_t RunDijkstra(const Grid<K>& grid, Q& queue, std::vector<Key>& dist) {
  std::fill(dist.begin(), dist.end(), kInf);
  dist[0] = 0;
  queue.push(0, 0, 0);
  uint64_t checksum = 0;

  while (!queue.empty()) {
    auto [d, u] = queue.pop();
    if (d > dist[u]) continue;  // stale entry
    checksum += d;
    for (int i = u * 4; i < u * 4 + 4; i++) {
      const int v = grid.neighbour[i];
      if (v < 0) continue;
      const uint32_t index = grid.index[i];
      const Key next = d + grid.weights[index];
      if (next < dist[v]) {
        dist[v] = next;
        queue.push(index, next, v);
      }
    }
  }
  return checksum;
}

template <uint32_t K, template <uint32_t> class Adapter, bool kDense>
void Run(benchmark::State& state) {
  std::array<Key, K> weights = DenseWeights<K>();
  if constexpr (!kDense) {
    static_assert(K == kSparse.size());
    weights = kSparse;
  }
  const Grid<K> grid(weights, state.range(0), 20260826);
  auto queue = std::make_unique<Adapter<K>>(weights);
  std::vector<Key> dist(grid.vertices);

  for (auto _ : state) {
    queue->clear();
    benchmark::DoNotOptimize(RunDijkstra(grid, *queue, dist));
  }
  state.SetItemsProcessed(state.iterations() * grid.vertices);
}

// side is the grid edge length, so the graph has side^2 vertices. The dense
// runs use the weights 0..K-1, where DialQueue applies and K is the whole
// point: its pop is O(1) while WeightQueue compares K fronts. The sparse run
// uses weights DialQueue cannot take at all.
int RegisterAll() {
  for (int64_t side : {64, 256}) {
    auto add = [&](const std::string& name, void (*fn)(benchmark::State&)) {
      benchmark::RegisterBenchmark(name, fn)->Arg(side)->ArgNames({"side"});
    };
    auto dense = [&]<uint32_t K>() {
      const std::string suffix = "/K:" + std::to_string(K);
      add("DialQueue" + suffix, Run<K, BucketAdapter, true>);
      add("WeightQueue" + suffix, Run<K, MultiAdapter, true>);
      add("PriorityQueue" + suffix, Run<K, HeapAdapter, true>);
    };
    dense.template operator()<2>();
    dense.template operator()<4>();
    dense.template operator()<8>();
    dense.template operator()<16>();

    add("WeightQueue/sparse", Run<4, MultiAdapter, false>);
    add("Dial/sparse", Run<4, DialAdapter, false>);
    add("PriorityQueue/sparse", Run<4, HeapAdapter, false>);
  }
  return 0;
}

const int kRegistered = RegisterAll();

}  // namespace
