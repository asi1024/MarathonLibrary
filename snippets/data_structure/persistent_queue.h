#pragma once

#include <cassert>
#include <utility>
#include <vector>


// Queue whose push and pop leave the old version as it is and return the id of a new one;
// version 0 is empty. push and pop take O(1) time, and front O(log n). The pushed values form
// a tree, and a version is a path of it from the root, given by the back node and the depth of
// the front; front finds the ancestor at that depth by jump pointers.
template <typename T>
class PersistentQueue {
public:
  struct Node { T value; int parent, jump, depth; };
  std::vector<Node> nodes = {{T(), 0, 0, 0}};
  std::vector<std::pair<int, int>> versions = {{0, 1}};  // {back node, depth of the front}

  inline int size(int v) const { return nodes[versions[v].first].depth - versions[v].second + 1; }
  inline bool empty(int v) const { return size(v) == 0; }

  int push(int v, const T& value) {
    const auto [back, front_depth] = versions[v];
    const Node& p = nodes[back];
    const Node& q = nodes[p.jump];
    const int jump = p.depth - q.depth == q.depth - nodes[q.jump].depth ? q.jump : back;
    nodes.push_back({value, back, jump, p.depth + 1});
    versions.push_back({int(nodes.size()) - 1, front_depth});
    return versions.size() - 1;
  }

  int pop(int v) {
    assert(!empty(v));
    versions.push_back({versions[v].first, versions[v].second + 1});
    return versions.size() - 1;
  }

  const T& front(int v) const {
    assert(!empty(v));
    auto [x, depth] = versions[v];
    while (nodes[x].depth > depth) {
      x = nodes[nodes[x].jump].depth >= depth ? nodes[x].jump : nodes[x].parent;
    }
    return nodes[x].value;
  }
};
