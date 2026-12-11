// Lab 9, Part B: nine-letter words that stay words as their letters are removed
// one at a time. The input is set by the constants WORD_FILE and K below.

#include "digraph.hpp"
#include "directed-bfs.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using std::string;
using std::vector;

// The input: a word file, and the length K of the words to find.
const string WORD_FILE = "dictionary.txt";
const size_t K = 9;

int main() {
  std::ifstream in(WORD_FILE);
  if (!in) {
    std::cerr << "Cannot open " << WORD_FILE << "\n";
    return 1;
  }
  const size_t k = K;

  // Vertex 0 is the empty word; words[v] is the word of vertex v, and
  // index[word] is its vertex.
  vector<string> words = {""};
  std::unordered_map<string, int> index = {{"", 0}};
  for (string w; in >> w;) {
    index[w] = words.size();
    words.push_back(w);
  }

  // An edge u -> w if w can be formed by adding one letter to u, i.e.,
  // if u is w with one letter removed.
  Digraph G(words.size());

  for (int w = 1; w < G.V(); w++)
    for (size_t i = 0; i < words[w].size(); i++) {
      if (i > 0 && words[w][i] == words[w][i - 1])
        continue;
      string u = words[w];
      u.erase(i, 1);
      auto it = index.find(u);
      if (it != index.end())
        G.addEdge(it->second, w);
    }

  std::cout << G.V() << " vertices, " << G.E() << " edges\n";

  // A word can be reduced to the empty word, one letter at a time, if and only
  // if it is reachable from the empty word.
  int count = 0;

  DirectedBFS bfs(G, 0);

  for (int v = 1; v < G.V(); v++) {
    if (words[v].size() != k || !bfs.isReachable(v))
      continue;
    count++;
    vector<int> path = bfs.pathTo(v); // "", ..., v
    for (size_t p = path.size() - 1; p >= 1; p--) {
      std::cout << words[path[p]];
      if (p > 1)
        std::cout << " -> ";
    }
    std::cout << "\n";
  }
  std::cout << count << (count == 1 ? " word" : " words") << " with " << k
            << " letters\n";
}
