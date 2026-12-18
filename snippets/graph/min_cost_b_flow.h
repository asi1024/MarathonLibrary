#pragma once

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

#include "snippets/graph/csr_graph.h"


// Minimum-cost b-flow, with lower bounds and negative costs, by capacity scaling with potentials:
// O((n + m) log U) Dijkstras for the largest capacity or supply U.
//
// Example: the least cost of sending f from s to t.
//
//   struct Edge { int u, v; long long lower, upper, cost; };  // std::vector<Edge> edges
//   std::vector<long long> b(n);
//   b[s] = f, b[t] = -f;
//   MinCostBFlow<long long, long long> flow(b);
//   for (const Edge& e : edges) flow.AddEdge(e.u, e.v, e.lower, e.upper, e.cost);
//   bool ok = flow.Solve();  // false if it cannot be sent
//   long long total = 0;
//   for (int i = 0; i < (int)edges.size(); i++) total += edges[i].cost * flow.GetFlow(i);
//
// To send any amount in [l, r], leave b at 0 and add an edge from t to s of bounds l, r and cost 0.

template <class Flow, class Cost>
class MinCostBFlow {
public:
  struct Arc {
    int to;
    Flow cap;  // residual capacity
    Cost cost;
  };
  int n;
  std::vector<Flow> excess;  // the supply minus the net outflow
  std::vector<Cost> potential;
  std::vector<Arc> arcs;  // arc 2i is the edge i, and arc 2i + 1 its reverse
  std::vector<Flow> lower;

  // b[v] is the supply of v, or minus its demand.
  MinCostBFlow(const std::vector<Flow>& b) : n(b.size()), excess(b), potential(n) {}

  // An edge from s to t with flow in [l, u], costing c per unit.
  void AddEdge(int s, int t, Flow l, Flow u, Cost c) {
    arcs.push_back({t, u - l, c});
    arcs.push_back({s, 0, -c});
    lower.push_back(l);
    excess[s] -= l;
    excess[t] += l;
  }

  inline Flow GetFlow(int i) const { return lower[i] + arcs[2 * i + 1].cap; }

  // Returns whether a b-flow exists. If so, the flow has minimum cost and potential is an optimal
  // dual: c + p[s] - p[t] >= 0 for every arc from s to t with residual capacity.
  bool Solve() {
    std::vector<std::pair<int, int>> entries;
    for (int k = 0; k < (int)arcs.size(); k++) entries.push_back({Tail(k), k});
    g = CsrGraph<int>(n, entries);
    Flow top = 1, delta = 1;
    for (const Flow x : excess) top = std::max({top, x, -x});
    for (const Arc& a : arcs) top = std::max(top, a.cap);
    while (delta <= top / 2) delta *= 2;
    for (; delta > 0; delta /= 2) {
      for (int k = 0; k < (int)arcs.size(); k++) {
        if (arcs[k].cap >= delta && Reduced(k) < 0) Push(k, arcs[k].cap);
      }
      while (Dijkstra(delta)) {
        // Along the shortest path tree, now of zero reduced cost, to each deficit it reached.
        for (const int t : sinks) {
          Flow f = -excess[t];
          int v = t;
          for (; parent[v] != -1; v = Tail(parent[v])) f = std::min(f, arcs[parent[v]].cap);
          f = std::min(f, excess[v]);
          if (f < delta) continue;
          for (v = t; parent[v] != -1; v = Tail(parent[v])) Push(parent[v], f);
        }
      }
    }
    return std::ranges::all_of(excess, [](Flow x) { return x == 0; });
  }

  // After Solve() succeeds, an optimal dual bounded by (n - 1) max |c|: the shortest distances
  // over the residual arcs from a virtual source. O(nm).
  std::vector<Cost> BoundedPotential() const {
    std::vector<Cost> p(n);
    for (bool updated = true; updated;) {
      updated = false;
      for (int k = 0; k < (int)arcs.size(); k++) {
        const Cost d = p[Tail(k)] + arcs[k].cost;
        if (arcs[k].cap > 0 && d < p[arcs[k].to]) p[arcs[k].to] = d, updated = true;
      }
    }
    return p;
  }

private:
  CsrGraph<int> g;  // g[v]: the arcs out of v
  std::vector<int> parent, sinks;
  std::vector<Cost> dist;

  inline int Tail(int k) const { return arcs[k ^ 1].to; }
  inline Cost Reduced(int k) const {
    return arcs[k].cost + potential[Tail(k)] - potential[arcs[k].to];
  }

  inline void Push(int k, Flow f) {
    arcs[k].cap -= f;
    arcs[k ^ 1].cap += f;
    excess[Tail(k)] -= f;
    excess[arcs[k].to] += f;
  }

  // Dijkstra on reduced costs over the arcs of capacity at least delta, from the vertices of excess
  // at least delta until it has reached every vertex of deficit at least delta (into sinks). The
  // potentials then go up by the distances, capped at the last one, keeping reduced costs >= 0.
  bool Dijkstra(Flow delta) {
    const Cost INF = std::numeric_limits<Cost>::max();
    dist.assign(n, INF);
    parent.assign(n, -1);
    sinks.clear();
    std::priority_queue<std::pair<Cost, int>, std::vector<std::pair<Cost, int>>, std::greater<>> pq;
    int deficits = 0;
    for (int v = 0; v < n; v++) {
      if (excess[v] >= delta) pq.push({dist[v] = 0, v});
      deficits += excess[v] <= -delta;
    }
    Cost last = 0;
    while (!pq.empty() && (int)sinks.size() < deficits) {
      const auto [d, u] = pq.top();
      pq.pop();
      if (d > dist[u]) continue;
      last = d;
      if (excess[u] <= -delta) sinks.push_back(u);
      for (const int k : g[u]) {
        const int v = arcs[k].to;
        if (arcs[k].cap < delta || d + Reduced(k) >= dist[v]) continue;
        pq.push({dist[v] = d + Reduced(k), v});
        parent[v] = k;
      }
    }
    for (int v = 0; v < n; v++) potential[v] += std::min(dist[v], last);
    return !sinks.empty();
  }
};
