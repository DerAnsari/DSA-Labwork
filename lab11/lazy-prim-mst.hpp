#pragma once

#include "weighted-graph.hpp"
#include <algorithm>
#include <functional>
#include <queue>
#include <vector>

class LazyPrimMST {
  std::vector<Edge> mst;
  double totalWeight;
  // STL priority queue with greater comparator for min-heap (default is
  // max-heap)
  std::priority_queue<Edge, std::vector<Edge>, std::greater<Edge>> minPQ;
  std::vector<bool> marked;

  void visit(const EdgeWeightedGraph &G, int v) {
    marked[v] = true;
    for (const Edge &e : G.adj(v)) {
      if (!marked[e.other(v)]) {
        minPQ.push(e);
      }
    }
  }

public:
  LazyPrimMST(const EdgeWeightedGraph &G)
      : totalWeight(0.0), marked(G.V(), false) {
    visit(G, 0);

    while (!minPQ.empty() && std::size(mst) < G.V() - 1) {
      Edge e = minPQ.top();
      minPQ.pop();
      int v = e.either();
      int w = e.other(v);

      if (marked[v] && marked[w])
        continue;

      mst.push_back(e);
      totalWeight += e.weight();

      if (!marked[v])
        visit(G, v);
      if (!marked[w])
        visit(G, w);
    }
  }
  const std::vector<Edge> &edges() const { return mst; }

  double weight() const { return totalWeight; }

  // Check if we found a valid MST (graph must be connected)
  bool isValid(const EdgeWeightedGraph &G) const {
    return std::size(mst) == G.V() - 1;
  }
};
