#pragma once

#include "digraph.hpp"
#include <algorithm>
#include <vector>

// Lab 8, Part C: find a directed cycle in a digraph, if there is one.
class DirectedCycle {
  std::vector<bool> marked;
  std::vector<int> edgeTo;
  std::vector<bool> onStack; // onStack[v]: is dfs(G, v) still running?
  std::vector<int> _cycle; // a directed cycle w -> ... -> v -> w, as w ... v w
                           // (empty if none)

public:
  DirectedCycle(const Digraph &G)
      : marked(G.V(), false), edgeTo(G.V(), -1), onStack(G.V(), false) {
    for (int v = 0; v < G.V() && !hasCycle(); v++)
      if (!marked[v])
        dfs(G, v);
  }

  bool hasCycle() const { return !_cycle.empty(); }

  // The vertices of a directed cycle, with the first vertex repeated at the
  // end; empty if there is none.
  const std::vector<int> &cycle() const { return _cycle; }

private:
  void dfs(const Digraph &G, int v) {
    marked[v] = true;
    onStack[v] = true;
    for (int w : G.adj(v)) {
      if (hasCycle())
        return;
      if (!marked[w]) {
        edgeTo[w] = v;
        dfs(G, w);
      } else if (onStack[w]) {
        // v -> w closes a cycle: collect v ... w, reverse, add w again
        for (int x = v; x != w; x = edgeTo[x])
          _cycle.push_back(x);
        _cycle.push_back(w);
        std::reverse(_cycle.begin(), _cycle.end());
        _cycle.push_back(w);
      }
    }
    onStack[v] = false;
  }
};
