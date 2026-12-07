#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <exception>

#include "data/package.hpp"
#include "search.hpp"
#include "sorting/sorting.h"
#include "hashing/hash_table.hpp"
#include "shipment/data_logistika.hpp"
#include "graph.hpp"
#include "route_optimizer.hpp"

using namespace std;

// Membaca input angka dengan aman
int inputInt(const string& pesan) {
    int nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }

        cout << "Input harus berupa angka!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

long long inputLong(const string& pesan) {
    long long nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }

        cout << "Input harus berupa angka!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Menampilkan seluruh paket
void menuDataPaket() {
    cout << "\n=== DATA PAKET ===\n";
    printPackages(getPackages());
}

// Menambah paket
void menuTambahPaket(HashTable& hashTable) {
    Package p;

    cout << "\n=== TAMBAH PAKET ===\n";

    cout << "ID Paket: ";
    getline(cin, p.id);

    for (const Package& existing : packages) {
        if (existing.id == p.id) {
            cout << "ID paket sudah digunakan!\n";
            return;
        }
    }

    cout << "Nama barang: ";
    getline(cin, p.name);

    cout << "Kategori: ";
    getline(cin, p.category);

    p.cost = inputLong("Biaya dasar: Rp");

    if (p.id.empty() || p.name.empty() ||
        p.category.empty() || p.cost < 0) {
        cout << "Data paket tidak valid!\n";
        return;
    }

    addPackage(p);
    insertHash(hashTable, p);

    cout << "Paket berhasil ditambahkan!\n";
}

// Searching
void menuSearching() {
    cout << "\n=== PENCARIAN PAKET ===\n";
    cout << "1. Berdasarkan nama\n";
    cout << "2. Berdasarkan kategori\n";
    cout << "3. Berdasarkan rentang biaya\n";

    int pilihan = inputInt("Pilih: ");

    if (pilihan == 1) {
        string keyword;
        cout << "Masukkan nama barang: ";
        getline(cin, keyword);

        printPackages(searchByName(keyword));
    }
    else if (pilihan == 2) {
        string kategori;
        cout << "Masukkan kategori: ";
        getline(cin, kategori);

        printPackages(searchByCategory(kategori));
    }
    else if (pilihan == 3) {
        long long minimum = inputLong("Biaya minimum: Rp");
        long long maksimum = inputLong("Biaya maksimum: Rp");

        printPackages(searchByCost(minimum, maksimum));
    }
    else {
        cout << "Pilihan tidak valid!\n";
    }
}

// Sorting
void menuSorting() {
    cout << "\n=== PENGURUTAN PAKET ===\n";
    cout << "1. Berdasarkan kategori A-Z\n";
    cout << "2. Biaya termurah ke termahal\n";
    cout << "3. Biaya termahal ke termurah\n";

    int pilihan = inputInt("Pilih: ");

    if (pilihan == 1) {
        sortByCategory(packages);
    }
    else if (pilihan == 2) {
        sortByCostAscending(packages);
    }
    else if (pilihan == 3) {
        sortByCostDescending(packages);
    }
    else {
        cout << "Pilihan tidak valid!\n";
        return;
    }

    printPackages(getPackages());
}

// Hash Table paket
void menuHashTable(const HashTable& hashTable) {
    cout << "\n=== HASH TABLE PAKET ===\n";

    string id;
    cout << "Masukkan ID paket: ";
    getline(cin, id);

    const Package* hasil = searchByID(hashTable, id);

    if (hasil != nullptr) {
        cout << "\nPaket ditemukan!\n";
        cout << "ID       : " << hasil->id << '\n';
        cout << "Nama     : " << hasil->name << '\n';
        cout << "Kategori : " << hasil->category << '\n';
        cout << "Biaya    : Rp" << hasil->cost << '\n';
    }
    else {
        cout << "Paket tidak ditemukan!\n";
    }
}

// Riwayat transaksi
void menuTambahTransaksi(TransactionHashTable& transaksi) {
    Transaction t;

    cout << "\n=== TAMBAH RIWAYAT TRANSAKSI ===\n";

    cout << "ID Transaksi: ";
    getline(cin, t.transactionID);

    cout << "ID Paket: ";
    getline(cin, t.packageID);

    cout << "Status: ";
    getline(cin, t.status);

    cout << "Riwayat: ";
    getline(cin, t.history);

    if (t.transactionID.empty() || t.packageID.empty()) {
        cout << "Data transaksi tidak valid!\n";
        return;
    }

    insertTransaction(transaksi, t);

    cout << "Riwayat transaksi berhasil disimpan!\n";
}

void menuCariTransaksi(const TransactionHashTable& transaksi) {
    string id;

    cout << "\n=== CARI RIWAYAT TRANSAKSI ===\n";
    cout << "ID Transaksi: ";
    getline(cin, id);

    const Transaction* hasil = searchTransaction(transaksi, id);

    if (hasil != nullptr) {
        cout << "\nTransaksi ditemukan!\n";
        cout << "ID Transaksi : " << hasil->transactionID << '\n';
        cout << "ID Paket     : " << hasil->packageID << '\n';
        cout << "Status       : " << hasil->status << '\n';
        cout << "Riwayat      : " << hasil->history << '\n';
    }
    else {
        cout << "Transaksi tidak ditemukan!\n";
    }
}

// Manifest pengiriman
void menuManifest() {
    cout << "\n=== MANAJEMEN MANIFEST ===\n";
    cout << "1. Tambah paket ke manifest\n";
    cout << "2. Hapus paket dari manifest\n";

    int pilihan = inputInt("Pilih: ");

    int id = inputInt("Masukkan ID paket: ");

    if (pilihan == 1) {
        for (const Package& p : packages) {
            try {
                if (stoi(p.id) == id) {
                    addToManifest(id, p.name, p.category,
                                  static_cast<float>(p.cost));
                    return;
                }
            }
            catch (const exception&) {
                continue;
            }
        }

        cout << "Paket tidak ditemukan!\n";
    }
    else if (pilihan == 2) {
        removeFromManifest(id);
    }
    else {
        cout << "Pilihan tidak valid!\n";
    }
}

// Proses pengiriman
void menuPengiriman() {
    cout << "\n=== PROSES PENGIRIMAN ===\n";

    int tujuan = inputInt("Masukkan titik tujuan (0-9): ");

    if (tujuan < 0 || tujuan >= JUMLAH_KOTA) {
        cout << "Titik tujuan tidak valid!\n";
        return;
    }

    processShipment(tujuan);
}

// BFS dan DFS
void menuTraversal() {
    cout << "\n=== GRAPH TRAVERSAL ===\n";
    cout << "1. Breadth First Search (BFS)\n";
    cout << "2. Depth First Search (DFS)\n";

    int pilihan = inputInt("Pilih: ");
    int awal = inputInt("Masukkan titik awal (0-9): ");

    if (pilihan == 1) {
        breadthFirstSearch(awal);
    }
    else if (pilihan == 2) {
        depthFirstSearch(awal);
    }
    else {
        cout << "Pilihan tidak valid!\n";
    }
}

// Dijkstra
void menuDijkstra(const Graph& graph) {
    cout << "\n=== DIJKSTRA - RUTE TERPENDEK ===\n";

    int tujuan = inputInt("Masukkan titik tujuan (0-9): ");

    ShortestPathResult hasil = shortestPath(graph, tujuan);

    if (hasil.unreachable) {
        cout << "Tujuan tidak dapat dijangkau!\n";
        return;
    }

    if (!hasil.valid) {
        cout << "Titik tujuan tidak valid!\n";
        return;
    }

    cout << "Rute terpendek: ";

    for (size_t i = 0; i < hasil.route.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << hasil.route[i];
    }

    cout << "\nJarak: " << hasil.distance << " km\n";
    cout << "Ongkir: Rp" << calculateShippingCost(hasil) << '\n';
}

// Minimum Spanning Tree
void menuMST(const Graph& graph) {
    cout << "\n=== MINIMUM SPANNING TREE ===\n";

    MSTResult hasil = minimumSpanningTree(graph);

    if (!hasil.valid) {
        cout << "Graf tidak terhubung!\n";
        return;
    }

    for (size_t i = 0; i < hasil.edges.size(); i++) {
        cout << hasil.edges[i].first << " - "
             << hasil.edges[i].second
             << " : " << hasil.weights[i] << " km\n";
    }

    cout << "Total bobot MST: "
         << hasil.totalWeight << " km\n";
}

// Program utama
int main() {
    loadPackages();

    HashTable hashTable;
    initializeHashTable(hashTable, packages);

    TransactionHashTable transaksi;

    Graph graph;
    graph.loadOfficialGraph();

    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "       FASTTRACK LOGISTICS SYSTEM\n";
        cout << "========================================\n";
        cout << "1.  Tampilkan Data Paket\n";
        cout << "2.  Tambah Paket\n";
        cout << "3.  Pencarian Paket\n";
        cout << "4.  Pengurutan Paket\n";
        cout << "5.  Hash Table - Cari ID Paket\n";
        cout << "6.  Tambah Riwayat Transaksi\n";
        cout << "7.  Cari Riwayat Transaksi\n";
        cout << "8.  Manajemen Manifest\n";
        cout << "9.  Proses Pengiriman\n";
        cout << "10. Graph Traversal (BFS & DFS)\n";
        cout << "11. Rute Terpendek (Dijkstra)\n";
        cout << "12. Minimum Spanning Tree (MST)\n";
        cout << "0.  Keluar\n";
        cout << "========================================\n";

        pilihan = inputInt("Pilih menu: ");

        switch (pilihan) {
            case 1:
                menuDataPaket();
                break;

            case 2:
                menuTambahPaket(hashTable);
                break;

            case 3:
                menuSearching();
                break;

            case 4:
                menuSorting();
                break;

            case 5:
                menuHashTable(hashTable);
                break;

            case 6:
                menuTambahTransaksi(transaksi);
                break;

            case 7:
                menuCariTransaksi(transaksi);
                break;

            case 8:
                menuManifest();
                break;

            case 9:
                menuPengiriman();
                break;

            case 10:
                menuTraversal();
                break;

            case 11:
                menuDijkstra(graph);
                break;

            case 12:
                menuMST(graph);
                break;

            case 0:
                cout << "Terima kasih telah menggunakan FastTrack Logistics!\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);

    return 0;
}
