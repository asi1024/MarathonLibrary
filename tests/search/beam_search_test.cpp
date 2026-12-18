#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <limits>
#include <tuple>

#include "snippets/common/prelude.h"
#include "snippets/data_structure/hash_map.h"
#include "snippets/data_structure/interval_heap.h"

namespace {

// The problems that the State below solves, chosen by the test.
// - EARLY_ANSWERS: the root has 4 children, of the costs in kChild. Child p has the answers of the
//   costs in kAnswer[p], and a child that has an answer of cost -1000 one turn later.
// - PLAIN: 3 actions a turn, which cost weight[turn][last action + 1][action]. Nothing is
//   finished, so the result is the best of the last turn.
// - NOTHING: no candidates at all.
enum Problem { EARLY_ANSWERS, PLAIN, NOTHING };
Problem problem;
bool reverse_order;  // whether Expand pushes in the reverse order

constexpr double kChild[4] = {30, 10, 20, 40};
constexpr double kAnswer[4][3] = {{9, 5, 7}, {15, 12, 18}, {14, 11, 16}, {8, 6, 13}};
int weight[4][4][3];
uint32_t zobrist[8][4];

// A copy of snippets/search/beam_search.h with the constants, Action and State filled in for the
// problems above. From `struct Candidate {` on, it has to be the same as the snippet, which the
// test CopiesTheSnippet checks.
struct BeamSearch {
  static constexpr uint32_t HASH_SIZE = 1 << 12;  // of RunTrace and RunCopy

  static constexpr int MAX_TURN = 4;
  static constexpr int MAX_STEP = 1;
  static constexpr size_t BEAM_WIDTH = 128;
  static constexpr size_t TOUR_CAPACITY = 30 * BEAM_WIDTH;
  static constexpr int SWEEP_WIDTH = 2;            // the States of a turn per sweep of RunLayered
  static constexpr bool RETURN_ON_FINISH = true;   // stop at the first answers
  static constexpr bool TRACK_PATH = true;         // fill Result::path
  static constexpr bool TRACK_STATE = true;        // Result::state is filled only then
  static constexpr uint32_t LAYER_HASH_SIZE = std::bit_ceil(16 * BEAM_WIDTH);  // of RunLayered

  using Hash = uint32_t;
  using Cost = double;
  using Compare = std::greater<Cost>;  // std::greater => lower is better
  static constexpr Cost BEST = -1e18;
  static constexpr Cost WORST = 1e18;
  static_assert(Compare()(WORST, BEST));

  struct Action {
    int v, prev;
    Cost w;
  };

  struct State {
    int turn = 0, last = -1;
    Cost cost = 0;
    Hash hash = 0;

    void MakeInitialNode() { turn = 0, last = -1, cost = 0, hash = 0; }

    template <typename Selector>
    void Expand(int parent, Selector& selector) {
      std::vector<std::tuple<int, Cost, bool>> pushes;  // the action, the cost and finished
      if (problem == EARLY_ANSWERS) {
        if (turn == 0) REP(p, 4) pushes.push_back({p, kChild[p], false});
        if (turn == 1) {
          REP(j, 3) pushes.push_back({j, kAnswer[last][j], true});
          pushes.push_back({3, 1000, false});
        }
        if (turn == 2) pushes.push_back({0, -1000, true});
      } else if (problem == PLAIN) {
        REP(v, 3) pushes.push_back({v, cost + weight[turn][last + 1][v], false});
      }
      if (reverse_order) std::reverse(ALL(pushes));
      for (const auto& [v, next, finished] : pushes) {
        if (!finished && !selector.Admits(next)) continue;
        selector.Push({v, last, next - cost}, next, hash ^ zobrist[turn][v], parent, finished);
      }
    }

    void MoveForward(Action a) { hash ^= zobrist[turn][a.v], cost += a.w, last = a.v, turn++; }
    void MoveBackward(Action a) { turn--, last = a.prev, cost -= a.w, hash ^= zobrist[turn][a.v]; }
  };

  struct Candidate {
    Action action;
    Cost cost;
    Hash hash;
    int parent;
  };

  struct Result {
    Cost cost = WORST;
    std::vector<Action> path;
    State state;
  };

  class History {
  public:
    std::vector<std::pair<int, Action>> nodes;
    int count = 0;
    Result best;

    int Add(int node, const Action& action) {
      if constexpr (!TRACK_PATH) return count++;
      nodes.push_back({node, action});
      return int(nodes.size()) - 1;
    }

    std::vector<Action> Path(int node) const {
      std::vector<Action> ret;
      for (; node >= 0; node = nodes[node].first) ret.push_back(nodes[node].second);
      std::reverse(ALL(ret));
      return ret;
    }

    bool Update(int node, const Candidate& candidate, const State& parent) {
      if (!Compare()(best.cost, candidate.cost)) return false;
      best.cost = candidate.cost;
      if constexpr (TRACK_PATH) {
        best.path = Path(node);
        best.path.push_back(candidate.action);
      }
      if constexpr (TRACK_STATE) {
        best.state = parent;
        best.state.MoveForward(candidate.action);
      }
      return true;
    }
  };

  class Queue {
  public:
    struct Entry {
      Cost cost;
      int slot, version;
      // Of equal costs the lower slot is the worse: free slots are taken in order, as TurnSelector
      // appends to candidates.
      bool operator<(const Entry& other) const {
        if (cost != other.cost) return Compare()(other.cost, cost);
        return slot > other.slot;
      }
    };

    IntervalHeap<Entry> heap;
    std::vector<int> versions;

    Queue() : versions(BEAM_WIDTH, 0) {
      REP(i, BEAM_WIDTH) heap.push(Entry{WORST, i, 0});
    }

    inline Cost worst() { return Max().cost; }

    int push(Cost cost) {
      const int i = Max().slot;
      heap.pop_max();
      update(i, cost);
      return i;
    }

    inline void update(int i, Cost cost) { heap.push(Entry{cost, i, ++versions[i]}); }

    inline int front() {
      const Entry& e = Min();
      return e.cost == WORST ? -1 : e.slot;
    }

    int pop() {
      const Entry e = Min();
      if (e.cost == WORST) return -1;
      heap.pop_min();
      update(e.slot, WORST);
      return e.slot;
    }

  private:
    inline const Entry& Min() {
      while (heap.min().version != versions[heap.min().slot]) heap.pop_min();
      return heap.min();
    }

    inline const Entry& Max() {
      while (heap.max().version != versions[heap.max().slot]) heap.pop_max();
      return heap.max();
    }
  };

  // The candidates that end at one turn, with a hash table of TABLE_SIZE slots.
  template <uint32_t TABLE_SIZE>
  class TurnSelector {
  public:
    static inline const Queue EMPTY_QUEUE;

    std::vector<Candidate> candidates;
    std::vector<Candidate> finished_candidates;
    std::vector<int> pushed;  // the indices of the candidates pushed, for RunLayered
    HashMap<int, TABLE_SIZE, 1> hash_to_index;
    Queue queue;

    TurnSelector() { candidates.reserve(BEAM_WIDTH); }

    inline bool Admits(const Cost& cost) { return Compare()(queue.worst(), cost); }

    void Push(const Action& action, const Cost& cost, const Hash& hash, int parent, bool finished) {
      if (finished) {
        finished_candidates.push_back(Candidate{action, cost, hash, parent});
        return;
      }
      if (!Admits(cost)) return;

      int& j = hash_to_index[hash];
      if (j < (int)candidates.size() && candidates[j].hash == hash) {
        if (!Compare()(candidates[j].cost, cost)) return;
        queue.update(j, cost);
      } else {
        j = queue.push(cost);
      }

      const Candidate candidate{action, cost, hash, parent};
      const bool appended = j == (int)candidates.size();
      if (appended || candidates[j].parent != parent) pushed.push_back(j);
      if (appended) candidates.push_back(candidate);
      else candidates[j] = candidate;
    }

    Candidate BestCandidate() { return candidates[queue.front()]; }

    inline bool Empty() const { return candidates.empty() && finished_candidates.empty(); }

    inline void Reset() {
      candidates.clear(), pushed.clear(), hash_to_index.Reset(), queue = EMPTY_QUEUE;
    }
    inline void ResetFinished() { finished_candidates.clear(); }
  };

  // What Expand pushes to: a candidate that ends step turns later goes to at[step], which is
  // nullptr past MAX_TURN. The TurnSelector of turn t is selectors[t % selectors.size()].
  template <uint32_t TABLE_SIZE>
  class Selector {
  public:
    std::array<TurnSelector<TABLE_SIZE>*, MAX_STEP + 1> at = {};

    Selector(std::vector<TurnSelector<TABLE_SIZE>>& selectors, int turn) {
      for (int step = 1; step <= MAX_STEP && turn + step <= MAX_TURN; step++) {
        at[step] = &selectors[(turn + step) % selectors.size()];
      }
    }

    inline bool Admits(const Cost& cost, int step = 1) {
      assert(1 <= step && step <= MAX_STEP);
      return at[step] && at[step]->Admits(cost);
    }

    inline void Push(const Action& action, const Cost& cost, const Hash& hash, int parent,
                     bool finished, int step = 1) {
      assert(1 <= step && step <= MAX_STEP);
      if (at[step]) at[step]->Push(action, cost, hash, parent, finished);
    }
  };

  // The index of the first State of a turn, where those of the last MAX_STEP + 1 turns are kept.
  static constexpr int Offset(int turn) { return turn % (MAX_STEP + 1) * int(BEAM_WIDTH); }

  class Tree {
  public:
    // A walk around the tree that visits its nodes in order. DOWN and UP enter and leave the node
    // of number id; a LEAF is entered, expanded and left. A HOOK is where the node of index id,
    // expanded in an earlier turn, gets the children that take several turns.
    enum Type { DOWN, UP, LEAF, HOOK };
    struct Step {
      Type type;
      int id;
      Action action;
    };

    State state;
    std::vector<Step> curr_tour;
    std::vector<Step> next_tour;
    int node_count = 0;
    std::vector<std::vector<Action>> buckets;
    std::vector<Action> prefix;
    std::vector<Action> pending;

    Tree(const State& state) : state(state) {
      curr_tour.reserve(TOUR_CAPACITY);
      next_tour.reserve(TOUR_CAPACITY);
      buckets.assign((MAX_STEP + 1) * BEAM_WIDTH, {});
    }

    void Dfs(Selector<HASH_SIZE>& selector) {
      if (curr_tour.empty()) {
        state.MakeInitialNode();
        state.Expand(0, selector);
        return;
      }
      // The moves down wait in pending for a leaf: a part of the tree without one costs no moves.
      for (const auto& [type, id, action] : curr_tour) {
        if (type == LEAF) {
          for (const Action& a : pending) state.MoveForward(a);
          pending.clear();
          state.MoveForward(action);
          state.Expand(id, selector);
          state.MoveBackward(action);
        } else if (type == DOWN) {
          pending.push_back(action);
        } else if (type == UP) {
          if (pending.empty()) state.MoveBackward(action);
          else pending.pop_back();
        }
      }
    }

    // Adds the candidates as the leaves of the given turn.
    void Update(const std::vector<Candidate>& candidates, int turn) {
      if (curr_tour.empty()) curr_tour.push_back({HOOK, 0, {}});  // the root

      for (const Candidate& candidate : candidates) {
        buckets[candidate.parent].push_back(candidate.action);
      }

      auto it = curr_tour.begin();

      while (it->type == DOWN && curr_tour.back().type == UP && it->id == curr_tour.back().id) {
        Action action = (it++)->action;
        state.MoveForward(action);
        prefix.push_back(action);
        curr_tour.pop_back();
      }

      int leaf = Offset(turn);
      const int oldest = Offset(turn + 1);  // the nodes from which no action ends later than this
      auto expand = [&](int id, const Action& action) {
        for (const Action& a : buckets[id]) next_tour.push_back({LEAF, leaf++, a});
        buckets[id].clear();
        if (id < oldest || id >= oldest + int(BEAM_WIDTH)) next_tour.push_back({HOOK, id, action});
      };
      auto close = [&](int id, const Action& action) {
        if (next_tour.back().type == DOWN) next_tour.pop_back();
        else next_tour.push_back({UP, id, action});
      };

      for (; it != curr_tour.end(); ++it) {
        const auto& [type, id, action] = *it;
        if (type == LEAF) {
          next_tour.push_back({DOWN, node_count, action});
          expand(id, action);
          close(node_count++, action);
        } else if (type == HOOK) {
          expand(id, action);
        } else if (type == DOWN) {
          next_tour.push_back(*it);
        } else {
          close(id, action);
        }
      }
      std::swap(curr_tour, next_tour);
      next_tour.clear();
    }

    std::vector<Action> Path(int parent) const {
      std::vector<Action> ret = prefix;
      if (curr_tour.empty()) return ret;  // the parent is the root
      for (const auto& [type, id, action] : curr_tour) {
        if (type == DOWN) {
          ret.push_back(action);
        } else if (type == UP) {
          ret.pop_back();
        } else if (id == parent) {
          if (type == LEAF) ret.push_back(action);
          return ret;
        }
      }
      assert(false);
      return {};
    }
  };

  Result RunTrace(const State& initial) {
    Tree tree(initial);
    std::vector<TurnSelector<HASH_SIZE>> selectors(MAX_STEP);
    Result best;

    auto update = [&](const Candidate& candidate) {
      if (!Compare()(best.cost, candidate.cost)) return false;
      best.cost = candidate.cost;
      if constexpr (TRACK_PATH || TRACK_STATE) {
        best.path = tree.Path(candidate.parent);
        best.path.push_back(candidate.action);
      }
      return true;
    };

    auto finish = [&]() {
      if constexpr (TRACK_STATE) {
        best.state = initial;
        best.state.MakeInitialNode();
        for (const Action& action : best.path) best.state.MoveForward(action);
      }
      return best;
    };

    REP(turn, MAX_TURN) {
      Selector selector(selectors, turn);
      tree.Dfs(selector);

      auto& next = *selector.at[1];
      const bool answered = !next.finished_candidates.empty();
      for (const Candidate& candidate : next.finished_candidates) update(candidate);
      next.ResetFinished();

      if (std::ranges::all_of(selectors, &TurnSelector<HASH_SIZE>::Empty)) return finish();

      if (turn == MAX_TURN - 1) {
        update(next.BestCandidate());
        return finish();
      }
      if (RETURN_ON_FINISH && answered) return finish();

      tree.Update(next.candidates, turn + 1);
      next.Reset();
    }

    assert(false);
    return {};
  }

  Result RunCopy(const State& initial) {
    History history;
    std::vector<TurnSelector<HASH_SIZE>> selectors(MAX_STEP);
    std::vector<State> beam((MAX_STEP + 1) * BEAM_WIDTH, initial);
    std::vector<int> nodes((MAX_STEP + 1) * BEAM_WIDTH, -1);
    int size = 1;
    beam[0].MakeInitialNode();

    REP(turn, MAX_TURN) {
      Selector selector(selectors, turn);
      REP(i, size) beam[Offset(turn) + i].Expand(Offset(turn) + i, selector);

      auto& next = *selector.at[1];
      const bool answered = !next.finished_candidates.empty();
      for (const Candidate& candidate : next.finished_candidates) {
        history.Update(nodes[candidate.parent], candidate, beam[candidate.parent]);
      }
      next.ResetFinished();

      if (std::ranges::all_of(selectors, &TurnSelector<HASH_SIZE>::Empty)) return history.best;

      if (turn == MAX_TURN - 1) {
        Candidate candidate = next.BestCandidate();
        history.Update(nodes[candidate.parent], candidate, beam[candidate.parent]);
        return history.best;
      }
      if (RETURN_ON_FINISH && answered) return history.best;

      size = next.candidates.size();
      REP(i, size) {
        const Candidate& candidate = next.candidates[i];
        const int j = Offset(turn + 1) + i;
        nodes[j] = history.Add(nodes[candidate.parent], candidate.action);
        beam[j] = beam[candidate.parent];
        beam[j].MoveForward(candidate.action);
      }
      next.Reset();
    }

    assert(false);
    return {};
  }

  Result RunLayered(const State& initial, int64_t stop_cycle) {
    History history;
    std::vector<TurnSelector<LAYER_HASH_SIZE>> selectors(MAX_TURN + 1);
    std::vector<std::vector<State>> states(MAX_TURN, std::vector<State>(BEAM_WIDTH));

    int root = selectors[0].queue.push(BEST);
    states[0][root] = initial;
    states[0][root].MakeInitialNode();

    while (true) {
      bool advanced = false;

      REP(turn, MAX_TURN) {
        if (!timer.within(stop_cycle)) return history.best;
        Selector selector(selectors, turn);
        bool answered = false;

        REP(w, SWEEP_WIDTH) {
          int i = selectors[turn].queue.pop();
          if (i < 0) break;
          advanced = true;
          State& parent = states[turn][i];

          int node = -1;
          if (turn > 0) {
            const Candidate& candidate = selectors[turn].candidates[i];
            node = history.Add(candidate.parent, candidate.action);
          }

          parent.Expand(node, selector);

          for (int step = 1; step <= MAX_STEP && selector.at[step]; step++) {
            auto& next = *selector.at[step];
            answered |= !next.finished_candidates.empty();
            for (const Candidate& candidate : next.finished_candidates) {
              history.Update(candidate.parent, candidate, parent);
            }
            next.ResetFinished();

            for (int k : next.pushed) {
              const Candidate& child = next.candidates[k];
              if (turn + step == MAX_TURN) {
                history.Update(child.parent, child, parent);
              } else {
                states[turn + step][k] = parent;
                states[turn + step][k].MoveForward(child.action);
              }
            }
            next.pushed.clear();
          }
        }
        if (RETURN_ON_FINISH && answered) return history.best;
      }

      if (!advanced) break;
    }

    return history.best;
  }
};

void Start(Problem p) {
  problem = p;
  std::mt19937 rng(1);
  for (auto& row : zobrist) for (uint32_t& z : row) z = rng();
}

std::vector<int> Moves(const BeamSearch::Result& result) {
  std::vector<int> ret;
  for (const BeamSearch::Action& a : result.path) ret.push_back(a.v);
  return ret;
}

// What the path costs, played from the initial State, which has to be the cost of the result.
double PathCost(const BeamSearch::Result& result) {
  BeamSearch::State state;
  state.MakeInitialNode();
  for (const BeamSearch::Action& a : result.path) state.MoveForward(a);
  return state.cost;
}

BeamSearch::Result Search(int way) {
  if (way == 0) return BeamSearch().RunTrace(BeamSearch::State());
  if (way == 1) return BeamSearch().RunCopy(BeamSearch::State());
  return BeamSearch().RunLayered(BeamSearch::State(), std::numeric_limits<int64_t>::max());
}

const char* const kWays[3] = {"RunTrace", "RunCopy", "RunLayered"};

// RunTrace and RunCopy stop at turn 2, the first with answers, with the best of all of them, and
// not at the first that improves the result. RunLayered expands children 1 and 2 of turn 1, the
// best two, in its first sweep, and stops with the best of their answers.
TEST(BeamSearchTest, ReturnOnFinishGivesTheBestAnswerOfTheTurn) {
  Start(EARLY_ANSWERS);
  for (const bool reverse : {false, true}) {
    reverse_order = reverse;
    REP(way, 3) {
      SCOPED_TRACE(std::string(kWays[way]) + (reverse ? ", reversed" : ""));
      const BeamSearch::Result result = Search(way);
      EXPECT_EQ(result.cost, way < 2 ? 5 : 11);
      EXPECT_EQ(Moves(result), (way < 2 ? std::vector<int>{0, 1} : std::vector<int>{2, 1}));
      EXPECT_EQ(PathCost(result), result.cost);
      EXPECT_EQ(result.state.cost, result.cost);
      EXPECT_EQ(result.state.turn, 2);
    }
  }
}

// With a beam wider than all the States of a turn, the three ways find the best of all the paths.
TEST(BeamSearchTest, AllWaysFindTheOptimumOfASmallProblem) {
  Start(PLAIN);
  std::mt19937 rng(2);
  REP(round, 10) {
    for (auto& table : weight) for (auto& row : table) for (int& w : row) w = rng() % 100;
    double best = 1e18;
    REP(moves, 81) {
      int last = -1, cost = 0;
      for (int t = 0, m = moves; t < 4; t++, m /= 3) {
        cost += weight[t][last + 1][m % 3];
        last = m % 3;
      }
      best = std::min<double>(best, cost);
    }
    for (const bool reverse : {false, true}) {
      reverse_order = reverse;
      REP(way, 3) {
        SCOPED_TRACE(std::string(kWays[way]) + (reverse ? ", reversed" : "") + ", round " +
                     std::to_string(round));
        const BeamSearch::Result result = Search(way);
        EXPECT_EQ(result.cost, best);
        EXPECT_EQ(result.path.size(), 4u);
        EXPECT_EQ(PathCost(result), result.cost);
        EXPECT_EQ(result.state.cost, result.cost);
      }
    }
  }
}

TEST(BeamSearchTest, WithoutAnAnswerTheCostIsWorst) {
  Start(NOTHING);
  REP(way, 3) {
    SCOPED_TRACE(kWays[way]);
    const BeamSearch::Result result = Search(way);
    EXPECT_EQ(result.cost, BeamSearch::WORST);
    EXPECT_TRUE(result.path.empty());
  }
}

// The lines from `struct Candidate {` to the end of the struct.
std::vector<std::string> SharedLines(const std::filesystem::path& path) {
  std::ifstream in(path);
  std::vector<std::string> lines;
  for (std::string line; std::getline(in, line);) {
    if (lines.empty() && line != "  struct Candidate {") continue;
    lines.push_back(line);
    if (line == "};") break;
  }
  return lines;
}

TEST(BeamSearchTest, CopiesTheSnippet) {
  const std::filesystem::path test = __FILE__;
  const std::vector<std::string> copy = SharedLines(test);
  const std::vector<std::string> snippet =
      SharedLines(test.parent_path() / "../../snippets/search/beam_search.h");
  ASSERT_GT(snippet.size(), 100u);
  const auto [a, b] = std::ranges::mismatch(copy, snippet);
  EXPECT_TRUE(a == copy.end() && b == snippet.end())
      << "the copy differs from the snippet at: " << (b == snippet.end() ? "the end" : *b);
}

}  // namespace
