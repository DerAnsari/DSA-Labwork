// Lab 9, Part A: word ladders.
// The input is set by the constants WORD_FILE, FROM and TO below.

#include "breadthfirstsearch.hpp"
#include "graph.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using std::string;
using std::vector;

// The input: a word file, and a ladder from FROM to TO.
const string WORD_FILE = "words5.txt";
const string FROM = "green";
const string TO = "brown";

// Do a and b have the same length and differ in exactly one position?
bool differByOne(const string &a, const string &b) {
  if (a.size() != b.size())
    return false;
  int diff = 0;
  for (size_t i = 0; i < a.size(); i++)
    if (a[i] != b[i] && ++diff > 1)
      return false;
  return diff == 1;
}

int main() {
  std::ifstream in(WORD_FILE);
  if (!in) {
    std::cerr << "Cannot open " << WORD_FILE << "\n";
    return 1;
  }

  // words[v] is the word of vertex v, and index[word] is its vertex.
  vector<string> words;
  std::unordered_map<string, int> index;
  for (string w; in >> w;) {
    index[w] = words.size();
    words.push_back(w);
  }

  // The word graph: an edge between every two words that differ in one letter.
  Graph G(words.size());
  for (int i = 0; i < G.V(); i++)
    for (int j = i + 1; j < G.V(); j++)
      if (differByOne(words[i], words[j]))
        G.addEdge(i, j);
  std::cout << G.V() << " words, " << G.E() << " edges\n";

  const string &from = FROM;
  const string &to = TO;
  for (const string &w : {from, to})
    if (!index.contains(w)) {
      std::cout << w << " is not in the word list\n";
      return 0;
    }

  BreadthFirstSearch bfs(G, index[from]);
  int t = index[to];
  if (!bfs.isConnected(t)) {
    std::cout << "no word ladder from " << from << " to " << to << "\n";
  } else {
    vector<int> path = bfs.pathTo(t);
    for (size_t k = 0; k < path.size(); k++)
      std::cout << (k ? " " : "") << words[path[k]];
    std::cout << "\n(" << path.size() << " words)\n";
  }
  int connected = 0, far = index[from];
  for (int v = 0; v < G.V(); v++)
    if (bfs.isConnected(v)) {
      connected++;
      if (bfs.dist(v) > bfs.dist(far))
        far = v; // strict > keeps the first in file order
    }
  std::cout << connected << " words are connected to " << from
            << "; the farthest one is " << words[far] << ", at distance "
            << bfs.dist(far) << "\n";
}
