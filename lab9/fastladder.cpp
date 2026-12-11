// Lab 9, Part C: word ladders in a large dictionary, with a faster construction
// of the word graph. The input is set by the constants WORD_FILE, FROM and TO
// below.

#include "breadthfirstsearch.hpp"
#include "graph.hpp"
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using std::string;
using std::vector;

// The input: a word file, and a ladder from FROM to TO.
const string WORD_FILE = "dictionary.txt";
const string FROM = "cold";
const string TO = "warm";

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
  // Two words differ in exactly one letter if and only if they give the same
  // pattern when that letter is replaced by '?'. bucket[p] is the list of the
  // words seen so far that give the pattern p.
  auto start = std::chrono::steady_clock::now();
  Graph G(words.size());
  std::unordered_map<string, vector<int>> bucket;

  for (int i = 0; i < G.V(); i++)
    for (size_t p = 0; p < words[i].size(); p++) {
      string pattern = words[i];
      pattern[p] = '?';
      vector<int> &b = bucket[pattern];
      for (int j : b)
        G.addEdge(j, i);
      b.push_back(i);
    }

  std::chrono::duration<double> elapsed =
      std::chrono::steady_clock::now() - start;
  std::cout << G.V() << " words, " << G.E() << " edges (" << elapsed.count()
            << " s)\n";

  const string &from = FROM;
  const string &to = TO;
  for (const string &w : {from, to})
    if (!index.contains(w)) {
      std::cout << w << " is not in the word list\n";
      return 0;
    }

  // TODO: as in wordladder.cpp, run BreadthFirstSearch from the vertex of from,
  // and print
  //       a shortest ladder from <from> to <to> and its number of words, or
  //         no word ladder from <from> to <to>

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
