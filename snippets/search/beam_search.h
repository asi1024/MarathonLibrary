#pragma once

#include "snippets/data_structure/hash_map.h"
#include "snippets/data_structure/interval_heap.h"


// Beam search: of the candidates of a turn, it keeps the BEAM_WIDTH of least cost, one per hash,
// for up to MAX_TURN turns. Set the constants, fill in Action and State, and run it in one of three
// ways:
// - RunTrace(initial) moves one State along the tree of actions, with MoveBackward: for a State
//   that is large to copy;
// - RunCopy(initial) copies a State per candidate kept, and needs no MoveBackward;
// - RunLayered(initial, stop) is chokudai search: it expands the best State left of each turn in
//   turn, over and over until the cycle stop, such as timer.stop. It keeps MAX_TURN * BEAM_WIDTH
//   States, for each turn a hash table of LAYER_HASH_SIZE slots of 24 bytes and, with TRACK_PATH,
//   an int and an Action for each State it expands.
//
// Expand pushes the candidates that follow from the State, each with its cost and hash after the
// action, and parent as it was given. One with finished set is an answer, and is not expanded. The
// result is the best of the answers and, if the search gets there, of the candidates of the last
// turn, finished or not; with none, its cost is WORST and its path empty. RETURN_ON_FINISH stops
// the search at the first turn at which answers end, with the best of them; RunLayered stops once
// the States of a turn that it expands in a sweep push one, with the best so far.
//
// An action may also take several turns. Set MAX_STEP to the most, and pass the number of turns as
// the last argument: selector.Admits(cost, step) and selector.Push(action, cost, hash, parent,
// finished, step). It then competes in the turn at which it ends, if that is within MAX_TURN. If
// the last action may end before MAX_TURN, also push one that waits for a turn: what is neither an
// answer nor ends exactly there is not in the result.
//
// Example: the shortest path from city 0 through all the n cities, for MAX_TURN >= n - 1.
//
//   struct Action {
//     int from, to;
//   };
//
//   struct State {
//     int pos, count;
//     std::bitset<64> visited;
//     Cost cost;
//     Hash hash;  // of visited; that of a candidate covers pos too
//
//     void MakeInitialNode() { pos = 0, count = 1, visited = 1, cost = 0, hash = 0; }
//
//     template <typename Selector>
//     void Expand(int parent, Selector& selector) {
//       const bool finished = count + 1 == n;
//       REP(v, n) {
//         if (visited[v]) continue;
//         const Cost next = cost + dist[pos][v];
//         if (!finished && !selector.Admits(next)) continue;
//         selector.Push({pos, v}, next, hash ^ zobrist[v] ^ zobrist_pos[v], parent, finished);
//       }
//     }
//
//     void MoveForward(Action a) { Flip(a), pos = a.to, count++, cost += dist[a.from][a.to]; }
//     void MoveBackward(Action a) { Flip(a), pos = a.from, count--, cost -= dist[a.from][a.to]; }
//     void Flip(Action a) { visited.flip(a.to), hash ^= zobrist[a.to]; }
//   };
//
//   BeamSearch::Result result = BeamSearch().RunTrace(BeamSearch::State());
//   for (BeamSearch::Action a : result.path) std::cout << a.to << "\n";
//
// Example: the most reward within MAX_TURN turns, where the way from pos to v takes travel[pos][v]
// turns, at most MAX_STEP, and Reward(v, t) is for reaching v at turn t. Action has the step too,
// by which MoveForward and MoveBackward move the turn of the State.
//
//     template <typename Selector>
//     void Expand(int parent, Selector& selector) {
//       REP(v, n) {
//         if (visited[v]) continue;
//         const int step = travel[pos][v];
//         const Cost next = cost - Reward(v, turn + step);
//         const Hash next_hash = hash ^ zobrist[v] ^ zobrist_pos[v];
//         if (!selector.Admits(next, step)) continue;
//         selector.Push({pos, v, step}, next, next_hash, parent, false, step);
//       }
//       if (!selector.Admits(cost)) return;
//       selector.Push({pos, pos, 1}, cost, hash ^ zobrist_pos[pos], parent, false);  // wait
//     }

struct BeamSearch {
  static constexpr uint32_t HASH_SIZE = 1 << 16;  // of RunTrace and RunCopy

  static constexpr int MAX_TURN = 100;
  static constexpr int MAX_STEP = 1;
  static constexpr size_t BEAM_WIDTH = 100;
  static constexpr size_t TOUR_CAPACITY = 30 * BEAM_WIDTH;
  static constexpr int SWEEP_WIDTH = 1;            // the States of a turn per sweep of RunLayered
  static constexpr bool RETURN_ON_FINISH = false;  // stop at the first answers
  static constexpr bool TRACK_PATH = true;         // fill Result::path
  static constexpr bool TRACK_STATE = false;       // Result::state is filled only then
  static constexpr uint32_t LAYER_HASH_SIZE = std::bit_ceil(16 * BEAM_WIDTH);  // of RunLayered

  using Hash = uint32_t;
  using Cost = double;
  using Compare = std::greater<Cost>;  // std::greater => lower is better
  static constexpr Cost BEST = -1e18;
  static constexpr Cost WORST = 1e18;
  static_assert(Compare()(WORST, BEST));

  struct Action {
    // [ FILL IN HERE ]
  };

  struct State {
    // Member variables
    // [ FILL IN HERE ]

    void MakeInitialNode() {
      // [ FILL IN HERE ]
      // cost = 0;
      // hash = 0;
      // REP(i, N) hash ^= kZobrist[i][cell[i]];
    }

    template <typename Selector>
    void Expand(int parent, Selector& selector) {
      // if (!finished && !selector.Admits(cost, step)) continue;  // before building action/hash
      // selector.Push(action, cost, hash, parent, finished, step);  // step turns, 1 if omitted
      // [ FILL IN HERE ]
    }

    void MoveForward(Action action) {
      // [ FILL IN HERE ]
    }

    void MoveBackward(Action action) {
      // [ FILL IN HERE ]
    }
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
