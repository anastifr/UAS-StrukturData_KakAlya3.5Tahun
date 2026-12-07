#include <string>

const int MAX_MANIFEST = 50;
const int JUMLAH_KOTA = 10; // titik 0 - 9 sesuai peta Versi A
struct Paket {
	int id;
	std::string kategori;
	std::string nama_barang;
	float biaya;
};

bool addToManifest(int idPaket, const std::string& namaBarang,
                   const std::string& kategori, float biaya);
bool removeFromManifest(int idPaket);
void processShipment(int kotaTujuan = -1);
void breadthFirstSearch(int startNode = 0);
void depthFirstSearch(int startNode = 0);
