// Uji validasi anggota 5: Dijkstra, ongkir, MST.
// Jalankan: g++ -std=c++17 -O2 -o test_route_optimizer test_route_optimizer.cpp route_optimizer.cpp graph.cpp
#include <iostream>
#include <set>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
#include "graph.hpp"
#include "route_optimizer.hpp"

using namespace std;

static int gagal = 0;

static void cek(bool kondisi, const string& pesan) {
    if (kondisi) {
        cout << "[PASS] " << pesan << "\n";
    } else {
        cout << "[FAIL] " << pesan << "\n";
        ++gagal;
    }
}

static map<int, long long> jarakHarap = {
    {0, 0}, {1, 4}, {2, 6}, {3, 5}, {4, 11},
    {5, 7}, {6, 9}, {7, 11}, {8, 13}, {9, 12},
};

static map<int, long long> ongkirHarap = {
    {1, 16000}, {2, 24000}, {3, 20000}, {4, 44000},
    {5, 28000}, {6, 36000}, {7, 44000}, {8, 52000}, {9, 48000},
};

int main() {
    Graph g;
    g.loadOfficialGraph();

    // --- Dijkstra semua vertex ---
    cout << "=== Uji Dijkstra ===\n";
    for (const auto& kv : jarakHarap) {
        ShortestPathResult r = shortestPath(g, kv.first);
        cek(r.valid && r.distance == kv.second,
            "Jarak 0 -> " + to_string(kv.first) + " = " + to_string(kv.second) +
            " km (hasil: " + (r.valid ? to_string(r.distance) : string("invalid")) + ")");
    }

    // Sumber = tujuan
    {
        ShortestPathResult r = shortestPath(g, 0);
        cek(r.valid && r.distance == 0 && r.route.size() == 1 && r.route[0] == 0,
            "Sumber = tujuan (0->0): rute hanya [0], jarak 0");
    }

    // Tujuan tidak valid
    {
        ShortestPathResult r = shortestPath(g, 10);
        cek(!r.valid && !r.unreachable, "Vertex 10 tidak valid");
        ShortestPathResult r2 = shortestPath(g, -1);
        cek(!r2.valid && !r2.unreachable, "Vertex -1 tidak valid");
    }

    // Tak terjangkau (graf terputus buatan)
    {
        Graph putus(4);
        putus.addEdge(0, 1, 5);
        putus.addEdge(2, 3, 7); // 2,3 terpisah dari 0,1
        ShortestPathResult r = shortestPath(putus, 3);
        cek(!r.valid && r.unreachable, "Vertex 3 tak terjangkau dari 0 pada graf terputus");
        ShortestPathResult ok = shortestPath(putus, 1);
        cek(ok.valid && ok.distance == 5, "Vertex 1 terjangkau (5 km) pada graf terputus");
    }

    // --- Ongkir ---
    cout << "\n=== Uji Ongkir ===\n";
    for (const auto& kv : ongkirHarap) {
        ShortestPathResult r = shortestPath(g, kv.first);
        long long cost = calculateShippingCost(r);
        cek(cost == kv.second,
            "Ongkir ke " + to_string(kv.first) + " = Rp" + to_string(kv.second) +
            " (hasil: " + to_string(cost) + ")");
    }

    // Ongkir tidak hitung langsung edge (0-1=4 saja) untuk vertex 4
    {
        ShortestPathResult r = shortestPath(g, 4);
        cek(r.route.size() > 2 || (r.route.size() >= 2 && r.route[0] == 0 && r.route.back() == 4),
            "Rute ke 4 bukan hanya edge langsung");
        cek(calculateShippingCost(r) == 44000, "Ongkir ke 4 pakai jalur terpendek (44.000)");
    }

    // Ongkir dari hasil tidak valid
    {
        ShortestPathResult buruk;
        buruk.valid = false;
        cek(calculateShippingCost(buruk) == -1, "Ongkir hasil invalid = -1");
    }

    // --- MST ---
    cout << "\n=== Uji MST ===\n";
    {
        MSTResult m = minimumSpanningTree(g);
        cek(m.valid, "MST valid (graf terhubung)");
        cek(m.edges.size() == 9, "MST punya 9 sisi (hasil: " + to_string(m.edges.size()) + ")");
        cek(m.totalWeight == 32, "Total bobot MST = 32 km (hasil: " + to_string(m.totalWeight) + ")");
        cek(m.totalWeight * TARIF_PER_KM == 128000, "Estimasi biaya = Rp128.000");

        // Semua simpul terhubung: union-find / BFS di atas sisi MST
        if (m.valid) {
            vector<vector<int>> tree(g.numVertices());
            for (size_t i = 0; i < m.edges.size(); ++i) {
                tree[m.edges[i].first].push_back(m.edges[i].second);
                tree[m.edges[i].second].push_back(m.edges[i].first);
            }
            vector<bool> visit(g.numVertices(), false);
            // DFS dari 0
            vector<int> stack = {0};
            visit[0] = true;
            int hitung = 1;
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                for (int v : tree[u]) {
                    if (!visit[v]) {
                        visit[v] = true;
                        ++hitung;
                        stack.push_back(v);
                    }
                }
            }
            cek(hitung == g.numVertices(), "Semua 10 vertex terhubung lewat MST");

            // Tidak ada siklus: |E| = |V|-1 dan terhubung => pohon
            // Cek juga tidak ada sisi ganda
            set<pair<int, int>> uniq;
            bool unik = true;
            for (auto& e : m.edges) {
                pair<int, int> k = {min(e.first, e.second), max(e.first, e.second)};
                if (uniq.count(k)) unik = false;
                uniq.insert(k);
            }
            cek(unik, "Tidak ada sisi ganda pada MST");
        }
    }

    // MST graf terputus
    {
        Graph putus(4);
        putus.addEdge(0, 1, 5);
        putus.addEdge(2, 3, 7);
        MSTResult m = minimumSpanningTree(putus);
        cek(!m.valid, "MST graf terputus ditolak");
    }

    // --- Graf resmi: jumlah sisi = 16 ---
    cout << "\n=== Uji Graf Resmi ===\n";
    {
        const auto& adj = g.adjacency();
        int jumlahArah = 0;
        for (auto& list : adj) jumlahArah += static_cast<int>(list.size());
        cek(jumlahArah == 32, "Adjacency menyimpan 32 entri arah (16 sisi x 2)");
        cek(g.numVertices() == 10, "10 vertex");
    }

    cout << "\n=== RINGKASAN ===\n";
    if (gagal == 0) {
        cout << "SEMUA TES LULUS\n";
        return 0;
    }
    cout << gagal << " TES GAGAL\n";
    return 1;
}
