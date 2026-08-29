#pragma once


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/unionfind.h
class RollbackUnionFind {
public:
  std::vector<int> data;
  std::vector<std::pair<int, int>> history;
  int components;

  RollbackUnionFind(int n) : data(n, -1), components(n) {}

  inline int Find(int x) const {
    while (data[x] >= 0) x = data[x];
    return x;
  }

  inline int Size(int x) const { return -data[Find(x)]; }
  inline bool Same(int x, int y) const { return Find(x) == Find(y); }

  bool Unite(int x, int y) {
    x = Find(x);
    y = Find(y);
    if (x == y) return false;
    if (data[x] > data[y]) std::swap(x, y);
    history.push_back({x, data[x]});
    history.push_back({y, data[y]});
    data[x] += data[y];
    data[y] = x;
    components--;
    return true;
  }

  bool Undo() {
    if (history.empty()) return false;
    for (int i = 0; i < 2; i++) {
      auto [index, value] = history.back();
      history.pop_back();
      data[index] = value;
    }
    components++;
    return true;
  }

  inline int Time() const { return history.size(); }

  inline void Rollback(int time) {
    while ((int)history.size() > time) Undo();
  }
};
