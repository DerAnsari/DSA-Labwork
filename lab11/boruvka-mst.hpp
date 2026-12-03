#pragma once

#include "union-find.hpp"
#include "weighted-graph.hpp"
#include <cstddef>
#include <vector>

// Lab 11: a minimum spanning tree with Boruvka's algorithm.
class BoruvkaMST {
  std::vector<Edge> _mst;       // the MST edges
  double _weight = 0.0;         // the total weight of the MST edges
  std::vector<int> _components; // the number of components
  long long _examined = 0;      // the number of edges examined

public:
  BoruvkaMST(const EdgeWeightedGraph &G) {
    UnionFind uf(G.V());
    std::vector<Edge> edges = G.edges(); // the edges that join two components
    int count = G.V();                   // the number of components
    _components.push_back(count);

    while (count > 1) {
      // cheapest[r]: the index in edges of the cheapest edge out of the
      // component with root r, or -1 if there is none (yet)
      std::vector<int> cheapest(G.V(), -1);
      size_t n{0}; // live edges for part B

      // Find the cheapest edge out of each component.
      for (size_t i = 0; i < edges.size(); i++) {
        _examined++;
        // TODO (Part A) ------ COMPLETED

        int v = edges[i].either();
        int u = edges[i].other(v);
        int rv = uf.find(v);
        int ru = uf.find(u);

        if (rv == ru)
          continue;

        edges[n] = edges[i];

        // we just check the cheapest edge and override if smaller
        if (cheapest[rv] == -1 ||
            edges[i].weight() < edges[cheapest[rv]].weight())
          cheapest[rv] = n;

        if (cheapest[ru] == -1 ||
            edges[i].weight() < edges[cheapest[ru]].weight())
          cheapest[ru] = n;

        n++;
      }
      // TODO (Part B) --------- COMPLETED
      edges.erase(edges.begin() + n, edges.end());

      // Add the cheapest edge out of each component.
      int before = count;
      // TODO (Part A)  --------- COMPLETED
      for (int r{0}; r < G.V(); r++) {
        if (cheapest[r] != -1) {
          Edge e = edges[cheapest[r]];
          int v = e.either();
          int u = e.other(v);

          if (uf.find(v) != uf.find(u)) {
            _mst.push_back(e);
            _weight += e.weight();
            uf.unify(v, u);
            count--;
          }
        }
      }

      if (count == before) // no edge was added: the components that are left
        break;             // are not connected to each other
      _components.push_back(count);
    }
  }

  // The edges of the MST, in the order they were added.
  const std::vector<Edge> &edges() const { return _mst; }

  // The total weight of the MST.
  double weight() const { return _weight; }

  // The number of components at the start (V), and after each phase.
  const std::vector<int> &components() const { return _components; }

  // The number of phases.
  int phases() const { return std::size(_components) - 1; }

  // The number of edges examined to find the cheapest edges, in all phases.
  long long examined() const { return _examined; }
};
