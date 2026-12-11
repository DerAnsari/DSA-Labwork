#pragma once

#include "digraph.hpp"
#include "directed-bfs.hpp"
#include <algorithm>
#include <forward_list>
#include <iostream>
#include <iterator>
#include <stack>
#include <string>
#include <vector>

// Lab 10: find an Euler cycle in a digraph (a directed cycle that uses every
// edge exactly once), if there is one, with Hierholzer's algorithm.
class EulerCycle {
  std::vector<int> _cycle; // an Euler cycle s ... s, as a list of E + 1
                           // vertices (empty if none)
  std::string _whyNot; // why there is no Euler cycle (empty if there is one)

public:
  EulerCycle(const Digraph &G) {
    int s = firstVertexWithEdge(G);
    _whyNot = check(G, s);
    if (_whyNot.empty())
      findCycle(G, s);
  }

  bool hasEulerCycle() const { return !_cycle.empty(); }

  // The vertices of an Euler cycle, with the first vertex repeated at the end;
  // empty if there is none.
  const std::vector<int> &cycle() const { return _cycle; }

  // Why there is no Euler cycle; empty if there is one.
  const std::string &whyNot() const { return _whyNot; }

private:
  // The first vertex with at least one outgoing edge, or -1 if the digraph has
  // no edges.
  static int firstVertexWithEdge(const Digraph &G) {
    for (int v = 0; v < G.V(); v++)
      if (G.outdegree(v) > 0)
        return v;
    return -1;
  }

  // Part A: return "" if G has an Euler cycle, and otherwise the reason why it
  // has none. s is the first vertex with an outgoing edge (-1 if there is
  // none).
  static std::string check(const Digraph &G, int s) {
    if (s == -1)
      return "no edges";

    for (int v = 0; v < G.V(); v++) {
      if (G.indegree(v) != G.outdegree(v))
        return "vertex " + std::to_string(v) + " has indegree " +
               std::to_string(G.indegree(v)) + " and outdegree " +
               std::to_string(G.outdegree(v));
    }

    DirectedBFS bfs(G, s);
    for (int v = 0; v < G.V(); v++) {
      if (G.outdegree(v) > 0 && !bfs.isReachable(v))
        return "vertex " + std::to_string(v) + " is not reachable from " +
               std::to_string(s);
    }

    return "";
  }

  // Part B: Hierholzer's algorithm, with an explicit stack.
  // Store an Euler cycle that starts and ends at s in _cycle.
  void findCycle(const Digraph &G, int s) {
    // nextEdge[v]: the first unused edge out of v, in adj(v)
    std::vector<std::forward_list<int>::const_iterator> nextEdge(G.V());
    for (int v = 0; v < G.V(); v++)
      nextEdge[v] = G.adj(v).begin();

    std::stack<int> path; // the current walk from s
    path.push(s);
    while (!path.empty()) {
      int v = path.top();
      if (nextEdge[v] != G.adj(v).end()) {
        int w = *nextEdge[v];
        ++nextEdge[v];
        path.push(w);
      } else {
        path.pop();
        _cycle.push_back(v);
      }
    }
    std::reverse(_cycle.begin(), _cycle.end());
  }
};
