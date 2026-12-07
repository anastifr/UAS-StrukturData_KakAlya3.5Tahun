#ifndef PACKAGE_HPP
#define PACKAGE_HPP

// ============================================================
// Member 2 - Package Data Management & Searching
// Struktur penyimpanan data paket (database in-memory)
// Data: Paket FastTrack Logistics sesuai soal (ID 101-120)
// ============================================================

#include <string>
#include <vector>

struct Package {
    std::string id;      // ID paket, contoh: "101"
    std::string name;    // nama barang
    std::string category;// kategori: Elektronik, Dokumen, Pakaian, Makanan
    long long cost;      // biaya dasar (Rp)
};

// --- Penyimpanan data (database) ---
// Satu wadah utama yang dipakai bersama oleh seluruh member.
extern std::vector<Package> packages;

// Muat data awal ke dalam penyimpanan (data sesuai soal).
void loadPackages();

// Tambah satu paket baru ke penyimpanan.
void addPackage(const Package& p);

// Ambil seluruh isi penyimpanan.
const std::vector<Package>& getPackages();

// Jumlah paket yang tersimpan.
int packageCount();

// Cetak daftar paket ke layar.
void printPackages(const std::vector<Package>& list);

#endif
