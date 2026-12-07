
#include <iostream>
#include <vector>

#include "../data/package.hpp"
#include "sorting.h"

using namespace std;

int main() {

    // Memuat database paket
    loadPackages();

    // Mengambil data paket
    vector<Package> packages = getPackages();

    cout << "========================================\n";
    cout << "       PENGUJIAN FITUR SORTING\n";
    cout << "          FASTTRACK LOGISTICS\n";
    cout << "========================================\n";

    // Pengujian 1: Sorting berdasarkan kategori
    cout << "\n1. SORTING BERDASARKAN KATEGORI (A-Z)\n";
    cout << "----------------------------------------\n";

    vector<Package> categoryData = packages;

    sortByCategory(categoryData);
    printPackages(categoryData);

    // Pengujian 2: Biaya termurah ke termahal
    cout << "\n2. BIAYA TERMURAH KE TERMAHAL\n";
    cout << "----------------------------------------\n";

    vector<Package> ascendingData = packages;

    sortByCostAscending(ascendingData);
    printPackages(ascendingData);

    // Pengujian 3: Biaya termahal ke termurah
    cout << "\n3. BIAYA TERMAHAL KE TERMURAH\n";
    cout << "----------------------------------------\n";

    vector<Package> descendingData = packages;

    sortByCostDescending(descendingData);
    printPackages(descendingData);

    cout << "\n========================================\n";
    cout << "       PENGUJIAN SORTING SELESAI\n";
    cout << "========================================\n";

    return 0;
}
