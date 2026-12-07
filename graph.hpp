#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <utility>

// Representasi graf tak berarah berbobot: adjacency list.
// simpul 0..9, sisi tak berarah (dibuat dua arah).
// Dipakai bersama oleh anggota lain (BFS/DFS) dan anggota 5 (Dijkstra, MST).
class Graph {
public:
    static const int NUM_VERTICES = 10;

    Graph();

    // Bangun graf kosong dengan n simpul.
    explicit Graph(int n);

    // Tambah sisi tak berarah (u, v) berbobot w.
    void addEdge(int u, int v, int w);

    int numVertices() const;

    // Daftar tetangga: (simpul_tetangga, bobot).
    const std::vector<std::vector<std::pair<int, int>>>& adjacency() const;

    // Muat ulang graf resmi ujian (10 simpul, 16 sisi).
    void loadOfficialGraph();

private:
    int n;
    std::vector<std::vector<std::pair<int, int>>> adj;
};

#endif
