#include <forward_list>
#include <iterator>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

class digraph {
  std::vector<std::forward_list<int>> adj_;
  int E_ = 0;

public:
  digraph(int V) : adj_(V) {}

  int V() const { return adj_.size(); }
  int E() const { return E_; }

  void addEdge(int v, int w) {
    adj_[v].push_front(w);
    ++E_;
  }

  const std::forward_list<int> &adj(int v) const { return adj_[v]; }

  int outDegree(int v) const {
    return std::distance(adj_[v].begin(), adj_[v].end());
  }

  int inDegree(int v) const {
    int count = 0;
    for (int u = 0; u < V(); ++u)
      for (int w : adj_[u])
        if (w == v)
          ++count;
    return count;
  }

  digraph reverse() const {
    digraph R(V());
    for (int v = 0; v < V(); ++v)
      for (int w : adj_[v])
        R.addEdge(w, v);
    return R;
  }

  std::string toString() const {
    std::ostringstream out;
    out << V() << " vertices, " << E() << " edges\n";
    for (int v = 0; v < V(); ++v) {
      out << v << ":";
      for (int w : adj_[v])
        out << " " << w;
      out << "\n";
    }
    return out.str();
  }
};

class DirectedBFS {
  std::vector<bool> marked;
  std::vector<int> edgeTo;
  std::vector<int> distTo;

  void bfs(const digraph &G, int s) {
    std::queue<int> q;
    q.push(s);
    marked[s] = true;
    distTo[s] = 0;
    while (!q.empty()) {
      int v = q.front();
      q.pop();
      for (int w : G.adj(v)) {
        if (!marked[w]) {
          q.push(w);
          marked[w] = true;
          edgeTo[w] = v;
          distTo[w] = distTo[v] + 1;
        }
      }
    }
  }
};
