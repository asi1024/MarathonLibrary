#pragma once

#include <atcoder/segtree>


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/beam_search.h
class BeamSearchQueue {
public:
  static constexpr int BEAM_SIZE = 100;
  using CostT = double;
  using Compare = std::greater<CostT>;  // std::greater => lower is better
  static constexpr CostT BEST = -1e18;
  static constexpr CostT WORST = 1e18;
  static_assert(Compare()(WORST, BEST));

  struct Node {
    CostT best, worst;
    int best_index, worst_index;
  };

  static Node FreeNode(int i) { return Node{WORST, WORST, i, i}; }
  static Node id() { return Node{WORST, BEST, -1, -1}; }
  static Node op(Node a, Node b) {
    bool take_best = Compare()(a.best, b.best);
    bool take_worst = Compare()(b.worst, a.worst);
    return Node{
      take_best ? b.best : a.best,
      take_worst ? b.worst : a.worst,
      take_best ? b.best_index : a.best_index,
      take_worst ? b.worst_index : a.worst_index,
    };
  }

  atcoder::segtree<Node, op, id> seg;

  BeamSearchQueue() {
    std::vector<Node> vec(BEAM_SIZE);
    REP(i, BEAM_SIZE) vec[i] = FreeNode(i);
    seg = atcoder::segtree<Node, op, id>(vec);
  }

  inline CostT best() { return seg.all_prod().best; }
  inline CostT worst() { return seg.all_prod().worst; }
  inline bool empty() { return best() == WORST; }

  int push(CostT cost) {
    Node node = seg.all_prod();
    if (!Compare()(node.worst, cost)) return -1;
    int i = node.worst_index;
    seg.set(i, Node{cost, cost, i, i});
    return i;
  }

  inline void update(int i, CostT value) { seg.set(i, Node{value, value, i, i}); }

  inline int front() {
    Node node = seg.all_prod();
    return node.best == WORST ? -1 : node.best_index;
  }

  int pop() {
    int i = front();
    if (i < 0) return -1;
    seg.set(i, FreeNode(i));
    return i;
  }
};


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/beam_search.h
struct BeamSearch {
  static constexpr uint32_t HASH_SIZE = 1 << 16;
  static_assert(std::has_single_bit(HASH_SIZE));

  static constexpr int MAX_TURN = 100;
  static constexpr size_t BEAM_WIDTH = BeamSearchQueue::BEAM_SIZE;
  static constexpr size_t TOUR_CAPACITY = 30 * BEAM_WIDTH;
  static constexpr int SWEEP_WIDTH = 1;
  static constexpr bool RETURN_ON_FINISH = false;
  static constexpr bool TRACK_PATH = true;
  static constexpr bool TRACK_STATE = false;

  using Hash = uint32_t;
  using Cost = BeamSearchQueue::CostT;
  using Compare = BeamSearchQueue::Compare;

  struct Action {
    // [ FILL IN HERE ]

    bool operator==(const Action& other) const {
      // [ FILL IN HERE ]
      return false;
    }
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
      // if (!finished && !selector.Admits(cost)) continue;  // before building action/hash
      // selector.Push(action, cost, hash, parent, finished);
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
    Cost cost = std::numeric_limits<Cost>::max();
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
      if (candidate.cost >= best.cost) return false;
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

  class Selector {
  public:
    std::vector<Candidate> candidates;
    std::vector<Candidate> finished_candidates;
    HashMap<int, HASH_SIZE, 1> hash_to_index;
    BeamSearchQueue queue;
    BeamSearchQueue empty_queue;

    Selector() { candidates.reserve(BEAM_WIDTH); }

    inline bool Admits(const Cost& cost) { return Compare()(queue.worst(), cost); }

    void Push(const Action& action, const Cost& cost, const Hash& hash, int parent, bool finished) {
      if (finished) {
        finished_candidates.push_back(Candidate{action, cost, hash, parent});
        return;
      }
      if (!Admits(cost)) return;
      Candidate candidate{action, cost, hash, parent};

      auto [found, j] = hash_to_index.Get(hash);
      if (found && candidates[j].hash == hash) {
        if (Compare()(candidates[j].cost, cost)) {
          candidates[j] = candidate;
          queue.update(j, cost);
        }
        return;
      }

      int i = queue.push(cost);
      hash_to_index.Set(hash, i);
      if (i == (int)candidates.size()) candidates.push_back(candidate);
      else candidates[i] = candidate;
    }

    Candidate BestCandidate() { return candidates[queue.front()]; }

    inline void Reset() { candidates.clear(); hash_to_index.Reset(); queue = empty_queue; }
    inline void ResetFinished() { finished_candidates.clear(); }
  };

  class Tree {
  public:
    State state;
    std::vector<std::pair<int, Action>> curr_tour;
    std::vector<std::pair<int, Action>> next_tour;
    int leaf_count = 0;
    std::vector<std::vector<Action>> buckets;
    std::vector<Action> prefix;

    Tree(const State& state) : state(state) {
      curr_tour.reserve(TOUR_CAPACITY);
      next_tour.reserve(TOUR_CAPACITY);
      buckets.assign(BEAM_WIDTH, {});
    }

    void Dfs(Selector& selector) {
      if (curr_tour.empty()) {
        state.MakeInitialNode();
        state.Expand(0, selector);
        return;
      }
      for (auto [leaf_index, action] : curr_tour) {
        if (leaf_index >= 0) {
          state.MoveForward(action);
          state.Expand(leaf_index, selector);
          state.MoveBackward(action);
        } else if (leaf_index == -1) {
          state.MoveForward(action);
        } else {
          state.MoveBackward(action);
        }
      }
    }

    void Update(const std::vector<Candidate>& candidates) {
      leaf_count = 0;

      if (curr_tour.empty()) {
        for (const Candidate& candidate : candidates) {
          curr_tour.push_back({leaf_count++, candidate.action});
        }
        return;
      }

      for (const Candidate& candidate : candidates) {
        buckets[candidate.parent].push_back(candidate.action);
      }

      auto it = curr_tour.begin();

      while (it->first == -1 && it->second == curr_tour.back().second) {
        Action action = (it++)->second;
        state.MoveForward(action);
        prefix.push_back(action);
        curr_tour.pop_back();
      }

      while (it != curr_tour.end()) {
        auto [leaf_index, action] = *(it++);
        if (leaf_index >= 0) {
          if (buckets[leaf_index].empty()) continue;
          next_tour.push_back({-1, action});
          for (Action new_action : buckets[leaf_index]) {
            next_tour.push_back({leaf_count++, new_action});
          }
          buckets[leaf_index].clear();
          next_tour.push_back({-2, action});
        } else if (leaf_index == -1) {
          next_tour.push_back({-1, action});
        } else {
          if (next_tour.back().first == -1) next_tour.pop_back();
          else next_tour.push_back({-2, action});
        }
      }
      std::swap(curr_tour, next_tour);
      next_tour.clear();
    }

    std::vector<Action> Path(int parent, int turn) const {
      std::vector<Action> ret = prefix;
      ret.reserve(turn);
      for (auto [leaf_index, action] : curr_tour) {
        if (leaf_index >= 0) {
          if (leaf_index == parent) {
            ret.push_back(action);
            return ret;
          }
        } else if (leaf_index == -1) {
          ret.push_back(action);
        } else {
          ret.pop_back();
        }
      }
      assert(false);
      return {};
    }
  };

  Result RunTrace(const State& initial) {
    Tree tree(initial);
    Selector selector;
    Result best;

    auto update = [&](const Candidate& candidate, int turn) {
      if (candidate.cost >= best.cost) return false;
      best.cost = candidate.cost;
      if constexpr (TRACK_PATH || TRACK_STATE) {
        best.path = tree.Path(candidate.parent, turn + 1);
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
      tree.Dfs(selector);

      for (const Candidate& candidate : selector.finished_candidates) {
        if (!update(candidate, turn)) continue;
        if (RETURN_ON_FINISH) return finish();
      }
      selector.ResetFinished();

      if (selector.candidates.empty()) return finish();

      if (turn == MAX_TURN - 1) {
        update(selector.BestCandidate(), turn);
        return finish();
      }

      tree.Update(selector.candidates);
      selector.Reset();
    }

    assert(false);
    return {};
  }

  Result RunCopy(const State& initial) {
    History history;
    Selector selector;
    std::vector<State> beam(1, initial), next_beam;
    std::vector<int> nodes(1, -1), next_nodes;
    beam[0].MakeInitialNode();

    REP(turn, MAX_TURN) {
      REP(i, beam.size()) beam[i].Expand(i, selector);

      for (const Candidate& candidate : selector.finished_candidates) {
        State& parent = beam[candidate.parent];
        if (!history.Update(nodes[candidate.parent], candidate, parent)) continue;
        if (RETURN_ON_FINISH) return history.best;
      }
      selector.ResetFinished();

      if (selector.candidates.empty()) return history.best;

      if (turn == MAX_TURN - 1) {
        Candidate candidate = selector.BestCandidate();
        history.Update(nodes[candidate.parent], candidate, beam[candidate.parent]);
        return history.best;
      }

      next_beam.clear();
      next_nodes.clear();
      for (const Candidate& candidate : selector.candidates) {
        next_nodes.push_back(history.Add(nodes[candidate.parent], candidate.action));
        next_beam.push_back(beam[candidate.parent]);
        next_beam.back().MoveForward(candidate.action);
      }
      std::swap(beam, next_beam);
      std::swap(nodes, next_nodes);
      selector.Reset();
    }

    assert(false);
    return {};
  }

  Result RunLayered(const State& initial, int64_t stop_cycle) {
    History history;
    std::vector<Selector> selectors(MAX_TURN + 1);
    std::vector<std::vector<State>> states(MAX_TURN, std::vector<State>(BEAM_WIDTH));

    int root = selectors[0].queue.push(BeamSearchQueue::BEST);
    states[0][root] = initial;
    states[0][root].MakeInitialNode();

    while (true) {
      bool advanced = false;

      REP(turn, MAX_TURN) {
        if (!timer.within(stop_cycle)) return history.best;
        Selector& next = selectors[turn + 1];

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

          parent.Expand(node, next);

          for (const Candidate& candidate : next.finished_candidates) {
            if (!history.Update(candidate.parent, candidate, parent)) continue;
            if (RETURN_ON_FINISH) return history.best;
          }
          next.ResetFinished();

          REP(k, next.candidates.size()) {
            const Candidate& child = next.candidates[k];
            if (child.parent != node) continue;
            if (turn + 1 == MAX_TURN) {
              history.Update(child.parent, child, parent);
            } else {
              states[turn + 1][k] = parent;
              states[turn + 1][k].MoveForward(child.action);
            }
          }
        }
      }

      if (!advanced) break;
    }

    return history.best;
  }
};
