#ifndef ROUTE_OPTIMIZER_HPP
#define ROUTE_OPTIMIZER_HPP

#include <vector>
#include "graph.hpp"

// Hasil Dijkstra dari simpul 0 ke tujuan.
struct ShortestPathResult {
    bool valid = false;       // false: tujuan tidak valid atau tak terjangkau
    bool unreachable = false; // true: tujuan ada tapi tidak terjangkau dari 0
    int destination = -1;
    long long distance = -1;  // km
    std::vector<int> route;   // urutan simpul, mis. 0 -> 3 -> 6 -> 9
};

// Hasil MST.
struct MSTResult {
    bool valid = false;             // false: graf terputus
    std::vector<std::pair<int, int>> edges; // pasangan simpul (u, v)
    std::vector<int> weights;       // bobot per sisi, selaras edges
    long long totalWeight = 0;      // km
};

// Tarif ongkir per kilometer (Rupiah).
const long long TARIF_PER_KM = 4000;

// Dijkstra dari Vertex 0 ke destination.
// Route kosong + valid=false jika tujuan di luar 0..n-1.
// unreachable=true jika tujuan valid tapi tidak terjangkau.
ShortestPathResult shortestPath(const Graph& g, int destination);

// Ongkir = jarak terpendek x TARIF_PER_KM. Pakai hasil Dijkstra, jangan hitung ulang.
long long calculateShippingCost(const ShortestPathResult& path);

// Prim's MST dari Vertex 0. Menghubungkan semua simpul bila graf terhubung.
MSTResult minimumSpanningTree(const Graph& g);

#endif
