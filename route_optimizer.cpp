#include "route_optimizer.hpp"

#include <queue>
#include <limits>
#include <algorithm>
#include <tuple>
#include <functional>

namespace {
const long long INF = std::numeric_limits<long long>::max();
}

ShortestPathResult shortestPath(const Graph& g, int destination) {
    ShortestPathResult result;
    result.destination = destination;

    const int n = g.numVertices();
    if (destination < 0 || destination >= n) {
        result.valid = false;
        return result;
    }

    const auto& adj = g.adjacency();
    std::vector<long long> dist(n, INF);
    std::vector<int> parent(n, -1);

    // Min-heap: (jarak, simpul). Simpul 0 selalu sumber.
    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    dist[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) {
            continue; // entri usang di heap
        }

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[destination] == INF) {
        // Sumber != tujuan dan tidak ada jalur.
        result.valid = false;
        result.unreachable = true;
        return result;
    }

    // Rekonstruksi jalur dari tujuan ke sumber, lalu balik.
    std::vector<int> path;
    for (int cur = destination; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
        if (cur == 0) {
            break;
        }
    }
    std::reverse(path.begin(), path.end());

    result.valid = true;
    result.distance = dist[destination];
    result.route = path;
    return result;
}

long long calculateShippingCost(const ShortestPathResult& path) {
    if (!path.valid || path.distance < 0) {
        return -1;
    }
    return path.distance * TARIF_PER_KM;
}

MSTResult minimumSpanningTree(const Graph& g) {
    MSTResult result;
    const int n = g.numVertices();
    if (n == 0) {
        return result;
    }

    const auto& adj = g.adjacency();
    std::vector<bool> inTree(n, false);

    // Min-heap: (bobot, simpul_asal, simpul_tujuan).
    // Simpul asal sudah masuk pohon, simpul tujuan belum.
    using Edge = std::tuple<int, int, int>;
    std::priority_queue<Edge, std::vector<Edge>, std::greater<Edge>> pq;

    inTree[0] = true;
    for (const auto& edge : adj[0]) {
        pq.push({edge.second, 0, edge.first});
    }

    int edgesTaken = 0;
    const int targetEdges = n - 1;

    while (edgesTaken < targetEdges && !pq.empty()) {
        int w = std::get<0>(pq.top());
        int u = std::get<1>(pq.top());
        int v = std::get<2>(pq.top());
        pq.pop();

        if (inTree[v]) {
            continue; // sudah dalam pohon, jangan bentuk siklus
        }

        inTree[v] = true;
        result.edges.push_back({u, v});
        result.weights.push_back(w);
        result.totalWeight += w;
        ++edgesTaken;

        for (const auto& edge : adj[v]) {
            if (!inTree[edge.first]) {
                pq.push({edge.second, v, edge.first});
            }
        }
    }

    if (edgesTaken != targetEdges) {
        // Graf terputus: pohon tidak mencakup semua simpul.
        result.valid = false;
        result.edges.clear();
        result.weights.clear();
        result.totalWeight = 0;
        return result;
    }

    result.valid = true;
    return result;
}
