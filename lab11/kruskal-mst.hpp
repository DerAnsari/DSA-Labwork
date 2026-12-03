#pragma once

#include "union-find.hpp"
#include "weighted-graph.hpp"
#include <algorithm>
#include <vector>

class KruskalMST {
  std::vector<Edge> mst;
  double totalWeight;

public:
  KruskalMST(const EdgeWeightedGraph &G) : totalWeight(0.0) {
    // Get all edges from the graph
    std::vector<Edge> edges = G.edges();

    // Sort edges by weight (ascending order)
    std::sort(edges.begin(), edges.end());

    // Use union-find to detect cycles
    UnionFind uf(G.V());

    // Process edges in ascending order of weight
    for (const Edge &e : edges) {
      int v = e.either();
      int w = e.other(v);

      // Skip if edge would create a cycle
      if (uf.find(v) == uf.find(w))
        continue;

      // Add edge to MST
      uf.unify(v, w);
      mst.push_back(e);
      totalWeight += e.weight();

      // Early termination: MST complete when we have V-1 edges
      if (std::size(mst) == G.V() - 1)
        break;
    }
  }

  const std::vector<Edge> &edges() const { return mst; }

  double weight() const { return totalWeight; }

  // Check if we found a valid MST (graph must be connected)
  bool isValid(const EdgeWeightedGraph &G) const {
    return std::size(mst) == G.V() - 1;
  }
};
