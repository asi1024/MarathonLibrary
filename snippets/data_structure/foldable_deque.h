#pragma once

#include <cassert>
#include <utility>
#include <vector>


// A deque that folds all its elements from front to back with op, which need not commute.
//
// Example: gcd of a sliding window.
//
//   using S = long long;
//   S op(S x, S y) { return std::gcd(x, y); }
//   S e() { return 0; }
//
//   FoldableDeque<S, op, e> d;
//   d.push_back(x);  // or push_front
//   d.pop_front();   // or pop_back
//   long long gcd = d.AllProd();

template <class S, S (*op)(S, S), S (*e)()>
class FoldableDeque {
public:
  // Entries {element, fold}. front_stack holds the front part with the first element on top and
  // folds from each element down to the bottom; back_stack the rest, with folds up from the bottom.
  std::vector<std::pair<S, S>> front_stack, back_stack;

  inline bool empty() const { return front_stack.empty() && back_stack.empty(); }
  inline int size() const { return front_stack.size() + back_stack.size(); }
  inline S AllProd() const { return op(FrontProd(), BackProd()); }

  inline const S& front() const {
    assert(!empty());
    return front_stack.empty() ? back_stack.front().first : front_stack.back().first;
  }
  inline const S& back() const {
    assert(!empty());
    return back_stack.empty() ? front_stack.front().first : back_stack.back().first;
  }

  inline void push_front(const S& x) { front_stack.push_back({x, op(x, FrontProd())}); }
  inline void push_back(const S& x) { back_stack.push_back({x, op(BackProd(), x)}); }

  S pop_front() {
    assert(!empty());
    if (front_stack.empty()) Rebuild((back_stack.size() + 1) / 2);
    S x = front_stack.back().first;
    front_stack.pop_back();
    return x;
  }

  S pop_back() {
    assert(!empty());
    if (back_stack.empty()) Rebuild(front_stack.size() / 2);
    S x = back_stack.back().first;
    back_stack.pop_back();
    return x;
  }

  inline S FrontProd() const { return front_stack.empty() ? e() : front_stack.back().second; }
  inline S BackProd() const { return back_stack.empty() ? e() : back_stack.back().second; }

  // Puts the first k elements in front_stack and the rest in back_stack, so that popping from
  // either end is amortized O(1).
  void Rebuild(int k) {
    std::vector<S> v;
    v.reserve(size());
    for (int i = front_stack.size() - 1; i >= 0; i--) v.push_back(front_stack[i].first);
    for (const auto& [x, fold] : back_stack) v.push_back(x);
    front_stack.clear();
    back_stack.clear();
    for (int i = k - 1; i >= 0; i--) push_front(v[i]);
    for (int i = k; i < (int)v.size(); i++) push_back(v[i]);
  }
};
