#include <iostream>
#include <string>
#include <limits>
#include <algorithm>
#include "graph.hpp"
#include "route_optimizer.hpp"

using namespace std;

// Format angka pemisah ribuan gaya Indonesia: 44000 -> "44.000"
static string formatRupiah(long long n) {
    if (n < 0) {
        return "-";
    }
    string s = to_string(n);
    string out;
    int count = 0;
    for (int i = static_cast<int>(s.size()) - 1; i >= 0; --i) {
        out.push_back(s[i]);
        ++count;
        if (count % 3 == 0 && i > 0) {
            out.push_back('.');
        }
    }
    reverse(out.begin(), out.end());
    return out;
}

static string formatRoute(const vector<int>& route) {
    string s;
    for (size_t i = 0; i < route.size(); ++i) {
        if (i > 0) {
            s += " -> ";
        }
        s += to_string(route[i]);
    }
    return s;
}

static void tampilkanJarakTerpendek(const Graph& g) {
    cout << "\n=== Jarak Terpendek dari Gudang Pusat (Vertex 0) ===\n";
    cout << "Masukkan vertex tujuan (0-9): ";

    int tujuan;
    if (!(cin >> tujuan)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid. Masukkan angka 0-9.\n";
        return;
    }

    ShortestPathResult hasil = shortestPath(g, tujuan);

    if (!hasil.valid && !hasil.unreachable) {
        cout << "Vertex tujuan tidak valid. Gunakan 0-9.\n";
        return;
    }

    if (hasil.unreachable) {
        cout << "Vertex " << tujuan << " tidak terjangkau dari Vertex 0.\n";
        return;
    }

    cout << "Vertex tujuan  : " << hasil.destination << "\n";
    cout << "Rute terpendek : " << formatRoute(hasil.route) << "\n";
    cout << "Total jarak    : " << hasil.distance << " km\n";
    cout << "Tarif per km   : Rp" << formatRupiah(TARIF_PER_KM) << "\n";

    long long ongkir = calculateShippingCost(hasil);
    cout << "Ongkir kirim   : Rp" << formatRupiah(ongkir) << "\n";
}

static void tampilkanSemuaOngkir(const Graph& g) {
    cout << "\n=== Rekap Jarak & Ongkir ke Semua Vertex ===\n";
    cout << "Vertex | Jarak (km) | Ongkir\n";
    cout << "-------+------------+--------------\n";
    for (int v = 0; v < g.numVertices(); ++v) {
        ShortestPathResult hasil = shortestPath(g, v);
        if (hasil.valid) {
            long long ongkir = calculateShippingCost(hasil);
            cout << "  " << v << "    | " << hasil.distance
                 << "          | Rp" << formatRupiah(ongkir) << "\n";
        } else {
            cout << "  " << v << "    | tidak terjangkau |\n";
        }
    }
}

static void tampilkanMST(const Graph& g) {
    cout << "\n=== Minimum Spanning Tree (Jaringan Distribusi Minimum) ===\n";
    MSTResult hasil = minimumSpanningTree(g);

    if (!hasil.valid) {
        cout << "Graf terputus. MST tidak dapat menghubungkan semua vertex.\n";
        return;
    }

    cout << "Sisi terpilih:\n";
    for (size_t i = 0; i < hasil.edges.size(); ++i) {
        cout << "  " << hasil.edges[i].first << " - " << hasil.edges[i].second
             << " = " << hasil.weights[i] << " km\n";
    }
    cout << "Jumlah sisi   : " << hasil.edges.size() << " (harusnya " << (g.numVertices() - 1) << ")\n";
    cout << "Total jarak   : " << hasil.totalWeight << " km\n";
    cout << "Tarif per km  : Rp" << formatRupiah(TARIF_PER_KM) << "\n";
    cout << "Estimasi biaya operasional: Rp"
         << formatRupiah(hasil.totalWeight * TARIF_PER_KM) << "\n";
}

static void tampilkanGraf(const Graph& g) {
    cout << "\n=== Graf Logistik (resmi ujian) ===\n";
    const auto& adj = g.adjacency();
    for (int u = 0; u < g.numVertices(); ++u) {
        cout << "Vertex " << u << " -> ";
        if (adj[u].empty()) {
            cout << "(tidak ada tetangga)";
        }
        for (size_t i = 0; i < adj[u].size(); ++i) {
            if (i > 0) {
                cout << ", ";
            }
            cout << adj[u][i].first << " (w=" << adj[u][i].second << ")";
        }
        cout << "\n";
    }
}

static void menu() {
    Graph g;
    g.loadOfficialGraph();

    int pilihan = 0;
    while (true) {
        cout << "\n========== FASTTRACK LOGISTICS ==========\n";
        cout << "Menu Anggota 5 - Rute & Distribusi\n";
        cout << "1. Lihat graf logistik\n";
        cout << "2. Cari jarak terpendek & ongkir (Dijkstra)\n";
        cout << "3. Rekap jarak & ongkir semua vertex\n";
        cout << "4. Minimum Spanning Tree (Prim)\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input tidak valid. Masukkan angka pilihan menu.\n";
            continue;
        }

        if (pilihan == 1) {
            tampilkanGraf(g);
        } else if (pilihan == 2) {
            tampilkanJarakTerpendek(g);
        } else if (pilihan == 3) {
            tampilkanSemuaOngkir(g);
        } else if (pilihan == 4) {
            tampilkanMST(g);
        } else if (pilihan == 0) {
            cout << "Terima kasih. Sampai jumpa.\n";
            break;
        } else {
            cout << "Pilihan tidak ada di menu.\n";
        }
    }
}

int main() {
    menu();
    return 0;
}
