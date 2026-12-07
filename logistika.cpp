#include "data_logistika.hpp"
#include <iostream>
#include <queue>
#include <stack>
#include <vector>

using namespace std;

Paket manifest[MAX_MANIFEST];
int jumlah_manifest = 0;

Paket data_paket[20] = {{101, "Elektronik", "Laptop Kerja 14 Inch", 45000},
                        {102, "Elektronik", "Monitor LED 24 Inch", 65000},
                        {103, "Elektronik", "Keyboard Mechanical", 25000},
                        {104, "Elektronik", "Powerbank 20.000 mAh", 20000},
                        {105, "Elektronik", "Printer Inkjet", 75000},
                        {106, "Dokumen", "Berkas Kontrak Kerja", 15000},
                        {107, "Dokumen", "Ijazah & Transkrip", 18000},
                        {108, "Dokumen", "Sertifikat Tanah", 22000},
                        {109, "Dokumen", "Buku Katalog Produk", 12000},
                        {110, "Dokumen", "Dokumen Pajak Tahunan", 16000},
                        {111, "Pakaian", "Jaket Denim Tebal", 28000},
                        {112, "Pakaian", "Sepatu Lari Olahraga", 32000},
                        {113, "Pakaian", "Kemeja Batik Lengan Panjang", 18000},
                        {114, "Pakaian", "Tas Ransel Gunung", 40000},
                        {115, "Pakaian", "Kaos Polos (1 Lusin)", 35000},
                        {116, "Makanan", "Kopi Biji Gayo 1 Kg", 24000},
                        {117, "Makanan", "Kue Kering Lebaran", 30000},
                        {118, "Makanan", "Madu Hutan Murni", 26000},
                        {119, "Makanan", "Keripik Pisang Cokelat", 14000},
                        {120, "Makanan", "Rendang Kemasan Vakum", 28000}};

// Graf jaringan cabang (Titik 0 - 9) berdasarkan peta Versi A
const vector<vector<pair<int, int>>> GRAF_CABANG = {
    {{1, 4}, {2, 6}, {3, 5}},         {{0, 4}, {4, 7}, {5, 3}},
    {{0, 6}, {3, 2}, {6, 8}},         {{0, 5}, {2, 2}, {5, 6}, {6, 4}},
    {{1, 7}, {7, 5}, {8, 9}, {9, 7}}, {{1, 3}, {3, 6}, {7, 4}, {9, 10}},
    {{2, 8}, {3, 4}, {9, 3}},         {{4, 5}, {5, 4}, {8, 2}},
    {{4, 9}, {7, 2}, {9, 6}},         {{4, 7}, {5, 10}, {6, 3}, {8, 6}}};

int cariIndeks(int idPaket)
{
	for (int i = 0; i < jumlah_manifest; i++) {
		if (manifest[i].id == idPaket)
			return i;
	}
	return -1;
}

bool addToManifest(int idPaket, const string& namaBarang,
                   const string& kategori, float biaya)
{
	if (jumlah_manifest >= MAX_MANIFEST) {
		cout << "Manifest penuh.\n";
		return false;
	}
	if (cariIndeks(idPaket) != -1) {
		cout << "Paket ID " << idPaket << " sudah ada di manifest.\n";
		return false;
	}

	manifest[jumlah_manifest++] = {idPaket, kategori, namaBarang, biaya};
	cout << "Paket ID " << idPaket << " (" << namaBarang
	     << ") masuk ke manifest.\n";
	return true;
}

bool removeFromManifest(int idPaket)
{
	int idx = cariIndeks(idPaket);
	if (idx == -1) {
		cout << "Paket ID " << idPaket << " tidak ada di manifest.\n";
		return false;
	}

	string namaDihapus = manifest[idx].nama_barang;
	for (int i = idx; i < jumlah_manifest - 1; i++) {
		manifest[i] = manifest[i + 1];
	}
	jumlah_manifest--;
	cout << "Paket ID " << idPaket << " (" << namaDihapus
	     << ") dihapus dari manifest.\n";
	return true;
}

void processShipment(int kotaTujuan)
{
	if (jumlah_manifest == 0) {
		cout << "Manifest kosong, tidak ada paket untuk dikirim.\n";
		return;
	}

	cout << "\n--- Proses Pengiriman ---\n";
	if (kotaTujuan >= 0 && kotaTujuan < JUMLAH_KOTA) {
		cout << "Rute: Gudang Pusat (0) -> Titik " << kotaTujuan
		     << "\n";
	}

	for (int i = 0; i < jumlah_manifest; i++) {
		cout << "- ID " << manifest[i].id << " ("
		     << manifest[i].nama_barang << " | " << manifest[i].kategori
		     << ") dikirim\n";
	}

	jumlah_manifest = 0;
	cout << "Pengiriman selesai, manifest dikosongkan.\n";
}

void breadthFirstSearch(int startNode)
{
	if (startNode < 0 || startNode >= JUMLAH_KOTA) {
		cout << "Titik awal tidak valid (0-9).\n";
		return;
	}

	vector<bool> visited(JUMLAH_KOTA, false);
	queue<int> q;

	visited[startNode] = true;
	q.push(startNode);

	cout << "\nBFS dari titik " << startNode << ": ";
	bool first = true;
	while (!q.empty()) {
		int curr = q.front();
		q.pop();

		if (!first)
			cout << " -> ";
		cout << curr;
		first = false;

		for (const auto& edge : GRAF_CABANG[curr]) {
			int next = edge.first;
			if (!visited[next]) {
				visited[next] = true;
				q.push(next);
			}
		}
	}
	cout << "\n";
}

void depthFirstSearch(int startNode)
{
	if (startNode < 0 || startNode >= JUMLAH_KOTA) {
		cout << "Titik awal tidak valid (0-9).\n";
		return;
	}

	vector<bool> visited(JUMLAH_KOTA, false);
	stack<int> s;
	s.push(startNode);

	cout << "\nDFS dari titik " << startNode << ": ";
	bool first = true;
	while (!s.empty()) {
		int curr = s.top();
		s.pop();

		if (visited[curr])
			continue;
		visited[curr] = true;

		if (!first)
			cout << " -> ";
		cout << curr;
		first = false;

		for (int i = static_cast<int>(GRAF_CABANG[curr].size()) - 1;
		     i >= 0; i--) {
			int next = GRAF_CABANG[curr][i].first;
			if (!visited[next]) {
				s.push(next);
			}
		}
	}
	cout << "\n";
}

int main()
{
	cout << "=== SIMULASI MODUL ANGGOTA 4 (FASTTRACK LOGISTICS) ===\n\n";

	cout << "[1] Menambah paket ke manifest:\n";
	addToManifest(data_paket[0].id, data_paket[0].nama_barang,
	              data_paket[0].kategori, data_paket[0].biaya); // 101
	addToManifest(data_paket[5].id, data_paket[5].nama_barang,
	              data_paket[5].kategori, data_paket[5].biaya); // 106
	addToManifest(data_paket[15].id, data_paket[15].nama_barang,
	              data_paket[15].kategori, data_paket[15].biaya); // 116
	// uji barang duplikat
	addToManifest(data_paket[0].id, data_paket[0].nama_barang,
	              data_paket[0].kategori, data_paket[0].biaya);

	cout << "\n[2] Menghapus paket dari manifest:\n";
	removeFromManifest(106);
	removeFromManifest(999); // uji barang tidak ada

	cout << "\n[3] Memproses pengiriman:\n";
	processShipment(7);
	processShipment(7); // uji saat manifest sudah kosong

	cout << "\n[4] Simulasi Graph Traversal (Mulai dari Titik 0):\n";
	breadthFirstSearch(0);
	depthFirstSearch(0);

	return 0;
}
