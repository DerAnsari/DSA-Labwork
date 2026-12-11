#pragma once

#include <vector>
#include <algorithm>
#include <queue>
#include "digraph.hpp"

class DirectedBFS {
    std::vector<bool> marked;
    std::vector<int> edgeTo;
    std::vector<int> distTo;
    int s;

public:
    DirectedBFS(const Digraph &G, int _s)
        : marked(G.V(), false), edgeTo(G.V(), -1), distTo(G.V(), -1), s(_s) {
        bfs(G, s);
    }

    bool isReachable(int v) const {
        return marked[v];
    }

    // number of edges on a shortest path from s to v (-1 if v is not reachable)
    int dist(int v) const {
        return distTo[v];
    }

    // A shortest path from s to v (empty if v is not reachable), as in DirectedDFS.
    std::vector<int> pathTo(int v) const {
        std::vector<int> path;
        if (!marked[v]) return path;
        for (int x = v; x != s; x = edgeTo[x])
            path.push_back(x);
        path.push_back(s);
        
        std::reverse(path.begin(), path.end());
        return path;
    }

private:
    void bfs(const Digraph &G, int s) {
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
