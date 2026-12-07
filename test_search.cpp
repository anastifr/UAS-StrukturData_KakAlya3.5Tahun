// ============================================================
// Tes sementara untuk bagian Member 2.
// File ini BUKAN main program tim. Main program (menu utama)
// dibuat Member 1, jadi file ini boleh dihapus saat integrasi.
// ============================================================

#include "package.hpp"
#include "search.hpp"
#include <iostream>

int main() {
    loadPackages();
    std::cout << "Jumlah paket dalam database: " << packageCount() << "\n\n";

    std::cout << "== searchByName(\"Buku\") ==\n";
    printPackages(searchByName("Buku"));
    std::cout << "\n";

    std::cout << "== searchByCategory(\"Elektronik\") ==\n";
    printPackages(searchByCategory("Elektronik"));
    std::cout << "\n";

    std::cout << "== searchByCost(15000, 30000) ==\n";
    printPackages(searchByCost(15000, 30000));
    std::cout << "\n";

    std::cout << "== searchByCost(1000000, 1) (input terbalik) ==\n";
    printPackages(searchByCost(1000000, 1));
    std::cout << "\n";

    std::cout << "== searchByName(\"zzz\") (tidak ada) ==\n";
    printPackages(searchByName("zzz"));

    return 0;
}
