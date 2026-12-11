// Lab 10, Parts A and B: test client for EulerCycle.
// Reads a digraph from a file, and prints an Euler cycle in it, if there is
// one. The input file is set by the constant DIGRAPH_FILE below.

#include "digraph.hpp"
#include "euler-cycle.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// The input: a digraph file, e.g., tinyEuler.txt, loops.txt, tinyDG.txt,
// twoCycles.txt, mediumEuler.txt or mediumDG.txt.
const std::string DIGRAPH_FILE = "tinyEuler.txt";

// Print at most this many vertices of the cycle.
const size_t MAX_PRINT = 12;

// Is c = c[0] c[1] ... c[E] an Euler cycle of G, i.e., c[0] == c[E], and the
// edges c[0] -> c[1], c[1] -> c[2], ..., c[E-1] -> c[E] are exactly the edges
// of G (each parallel edge as many times as it occurs in G)?
bool isEulerCycle(const Digraph &G, const std::vector<int> &c) {
  if (G.E() == 0 || c.size() != size_t(G.E()) + 1 || c.front() != c.back())
    return false;
  std::vector<std::pair<int, int>> edges, used;
  for (int v = 0; v < G.V(); v++)
    for (int w : G.adj(v))
      edges.push_back({v, w});
  for (size_t i = 0; i + 1 < c.size(); i++)
    used.push_back({c[i], c[i + 1]});
  std::sort(edges.begin(), edges.end());
  std::sort(used.begin(), used.end());
  return edges == used;
}

int main() {
  std::ifstream in(DIGRAPH_FILE);
  if (!in) {
    std::cerr << "Cannot open " << DIGRAPH_FILE << "\n";
    return 1;
  }
  Digraph G(in);
  std::cout << G.V() << " vertices, " << G.E() << " edges\n";

  EulerCycle euler(G);
  if (!euler.hasEulerCycle()) {
    std::cout << "no Euler cycle: " << euler.whyNot() << "\n";
    return 0;
  }
  const std::vector<int> &c = euler.cycle();
  std::cout << "Euler cycle:";
  for (size_t i = 0; i < c.size() && i < MAX_PRINT; i++)
    std::cout << " " << c[i];
  if (c.size() > MAX_PRINT)
    std::cout << " ... (" << c.size() << " vertices)";
  std::cout << "\n";
  if (!isEulerCycle(G, c))
    std::cout << "ERROR: this is not an Euler cycle of the digraph\n";
}
