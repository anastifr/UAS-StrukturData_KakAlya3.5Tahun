// ============================================================
// Member 2 - Package Data Management & Searching
// Implementasi penyimpanan data paket
// Dataset: FastTrack Logistics (soal UAS, Versi A) ID 101-120
// ============================================================

#include "package.hpp"
#include <iostream>
#include <iomanip>

// Definisi wadah data global.
// Seluruh member boleh membaca isinya, tetapi perubahan lewat fungsi di bawah.
std::vector<Package> packages;

// Data awal (seed) sesuai tabel "Data Paket" pada soal.
static const Package SEED[] = {
    {"101", "Laptop Kerja 14 Inch",           "Elektronik", 45000},
    {"102", "Monitor LED 24 Inch",            "Elektronik", 65000},
    {"103", "Keyboard Mechanical",            "Elektronik", 25000},
    {"104", "Powerbank 20.000 mAh",           "Elektronik", 20000},
    {"105", "Printer Inkjet",                 "Elektronik", 75000},
    {"106", "Berkas Kontrak Kerja",           "Dokumen",    15000},
    {"107", "Ijazah & Transkrip",             "Dokumen",    18000},
    {"108", "Sertifikat Tanah",               "Dokumen",    22000},
    {"109", "Buku Katalog Produk",            "Dokumen",    12000},
    {"110", "Dokumen Pajak Tahunan",          "Dokumen",    16000},
    {"111", "Jaket Denim Tebal",              "Pakaian",    28000},
    {"112", "Sepatu Lari Olahraga",           "Pakaian",    32000},
    {"113", "Kemeja Batik Lengan Panjang",    "Pakaian",    18000},
    {"114", "Tas Ransel Gunung",              "Pakaian",    40000},
    {"115", "Kaos Polos (1 Lusin)",           "Pakaian",    35000},
    {"116", "Kopi Biji Gayo 1 Kg",            "Makanan",    24000},
    {"117", "Kue Kering Lebaran",             "Makanan",    30000},
    {"118", "Madu Hutan Murni",               "Makanan",    26000},
    {"119", "Keripik Pisang Cokelat",         "Makanan",    14000},
    {"120", "Rendang Kemasan Vakum",          "Makanan",    28000},
};

void loadPackages() {
    packages.clear();
    for (const Package& p : SEED) {
        packages.push_back(p);
    }
}

void addPackage(const Package& p) {
    packages.push_back(p);
}

const std::vector<Package>& getPackages() {
    return packages;
}

int packageCount() {
    return (int)packages.size();
}

void printPackages(const std::vector<Package>& list) {
    if (list.empty()) {
        std::cout << "Tidak ada paket yang ditemukan.\n";
        return;
    }
    std::cout << std::left
              << std::setw(7)  << "ID"
              << std::setw(32) << "Nama Barang"
              << std::setw(14) << "Kategori"
              << "Biaya Dasar (Rp)\n";
    std::cout << std::string(60, '-') << "\n";
    for (const Package& p : list) {
        std::cout << std::left
                  << std::setw(7)  << p.id
                  << std::setw(32) << p.name
                  << std::setw(14) << p.category
                  << p.cost << "\n";
    }
    std::cout << "Total: " << list.size() << " paket\n";
}
