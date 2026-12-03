// Lab 11, Parts A and B: test client for BoruvkaMST.
// Reads an edge-weighted graph from a file (or makes a grid graph with random
// weights), finds a minimum spanning tree with Boruvka's algorithm, prints the
// edges added in each phase, and checks the result against Kruskal's algorithm.
// The input is set by the constants GRAPH_FILE and GRID below.

#include "boruvka-mst.hpp"
#include "kruskal-mst.hpp"
#include "lazy-prim-mst.hpp"
#include "union-find.hpp"
#include "weighted-graph.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// The input: an edge-weighted graph file, e.g., tinyEWG.txt, tiesEWG.txt,
// forestEWG.txt or randomEWG.txt.
const std::string GRAPH_FILE = "reportGraph.txt";

// If GRID > 0, the input is instead a GRID-by-GRID grid graph with random
// weights between 0 and 1, made with the seed SEED: vertex r * GRID + c is in
// row r and column c, and it has an edge to each of its (at most four)
// neighbors.
const int GRID = 0;
const unsigned int SEED = 247;

// Print at most this many edges of each phase.
const int MAX_PRINT = 8;

EdgeWeightedGraph gridGraph(int n, unsigned int seed) {
  EdgeWeightedGraph G(n * n);
  std::mt19937 rng(seed);
  for (int r = 0; r < n; r++)
    for (int c = 0; c < n; c++) {
      int v = r * n + c;
      if (c + 1 < n)
        G.addEdge(v, v + 1, rng() / 4294967296.0); // the neighbor to the right
      if (r + 1 < n)
        G.addEdge(v, v + n, rng() / 4294967296.0); // the neighbor below
    }
  return G;
}

std::string toString(const Edge &e) {
  int v = e.either();
  return std::to_string(v) + "-" + std::to_string(e.other(v));
}

// Do the edges in mst form a forest (no cycles) of the vertices 0 .. V-1?
bool isForest(int V, const std::vector<Edge> &mst) {
  UnionFind uf(V);
  for (const Edge &e : mst) {
    int v = e.either(), w = e.other(v);
    if (uf.find(v) == uf.find(w))
      return false;
    uf.unify(v, w);
  }
  return true;
}

// The time since start, in seconds.
double since(std::chrono::steady_clock::time_point start) {
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - start)
      .count();
}

int main() {
  EdgeWeightedGraph G(0);
  if (GRID > 0) {
    G = gridGraph(GRID, SEED);
  } else {
    std::ifstream in(GRAPH_FILE);
    if (!in) {
      std::cerr << "Cannot open " << GRAPH_FILE << "\n";
      return 1;
    }
    G = EdgeWeightedGraph(in);
  }
  std::cout << G.V() << " vertices, " << G.E() << " edges\n";

  auto start = std::chrono::steady_clock::now();
  BoruvkaMST boruvka(G);
  double boruvkaTime = since(start);

  // The edges of each phase: phase p adds components[p-1] - components[p]
  // edges.
  const std::vector<Edge> &mst = boruvka.edges();
  const std::vector<int> &components = boruvka.components();
  int next = 0; // the first edge of the phase
  for (int p = 1; p <= boruvka.phases(); p++) {
    int added = components[p - 1] - components[p];
    std::cout << "phase " << p << ":";
    for (int i = 0; i < added && i < MAX_PRINT && next + i < std::size(mst);
         i++)
      std::cout << " " << toString(mst[next + i]);
    if (added > MAX_PRINT)
      std::cout << " ...";
    std::cout << " (" << added << (added == 1 ? " edge, " : " edges, ")
              << components[p]
              << (components[p] == 1 ? " component" : " components")
              << " left)\n";
    next += added;
  }

  start = std::chrono::steady_clock::now();
  KruskalMST kruskal(G);
  double kruskalTime = since(start);

  start = std::chrono::steady_clock::now();
  LazyPrimMST prim(G);
  double primTime = since(start);

  char line[200];
  std::snprintf(line, sizeof line,
                "Boruvka: %zu edges, weight %.5f, %d %s, %lld edges examined\n",
                mst.size(), boruvka.weight(), boruvka.phases(),
                boruvka.phases() == 1 ? "phase" : "phases", boruvka.examined());
  std::cout << line;
  std::snprintf(line, sizeof line, "Kruskal: %zu edges, weight %.5f\n",
                kruskal.edges().size(), kruskal.weight());
  std::cout << line;
  std::snprintf(line, sizeof line,
                "time: Boruvka %.3f s, Kruskal %.3f s, lazy Prim %.3f s\n",
                boruvkaTime, kruskalTime, primTime);
  std::cout << line;

  if (!isForest(G.V(), mst))
    std::cout << "ERROR: the Boruvka edges contain a cycle\n";
  else if (mst.size() != kruskal.edges().size())
    std::cout << "ERROR: the Boruvka edges do not span the graph\n";
  else if (std::abs(boruvka.weight() - kruskal.weight()) >
           1e-9 * (1 + std::abs(kruskal.weight())))
    std::cout << "ERROR: the Boruvka edges are not a minimum spanning tree\n";
}
