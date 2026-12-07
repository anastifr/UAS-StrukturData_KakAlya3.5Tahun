#include "graph.hpp"

Graph::Graph() : n(0) {}

Graph::Graph(int vertices) : n(vertices), adj(vertices) {}

void Graph::addEdge(int u, int v, int w) {
    if (u < 0 || v < 0 || u >= n || v >= n) {
        return;
    }
    adj[u].push_back({v, w});
    adj[v].push_back({u, w}); // graf tak berarah
}

int Graph::numVertices() const {
    return n;
}

const std::vector<std::vector<std::pair<int, int>>>& Graph::adjacency() const {
    return adj;
}

void Graph::loadOfficialGraph() {
    n = NUM_VERTICES;
    adj.assign(n, {});

    // Graf resmi halaman 4 soal ujian: 10 simpul, 16 sisi tak berarah.
    addEdge(0, 1, 4);
    addEdge(0, 2, 6);
    addEdge(0, 3, 5);
    addEdge(1, 4, 7);
    addEdge(1, 5, 3);
    addEdge(2, 3, 2);
    addEdge(2, 6, 8);
    addEdge(3, 5, 6);
    addEdge(3, 6, 4);
    addEdge(4, 7, 5);
    addEdge(4, 8, 9);
    addEdge(5, 7, 4);
    addEdge(5, 9, 10);
    addEdge(6, 9, 3);
    addEdge(7, 8, 2);
    addEdge(8, 9, 6);
}
