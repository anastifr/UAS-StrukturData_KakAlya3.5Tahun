// ============================================================
// Member 2 - Package Data Management & Searching
// Implementasi fitur pencarian
//   searchByName()     -> Linear Search
//   searchByCategory() -> Linear Search
//   searchByCost()     -> Binary Search
// ============================================================

#include "search.hpp"
#include <algorithm>
#include <cctype>

// --- util: ubah string jadi huruf kecil semua (biar pencarian tidak pekas case) ---
static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return (char)std::tolower(c); });
    return s;
}

// ============================================================
// searchByName - LINEAR SEARCH
// Memeriksa satu per satu dari awal sampai akhir array,
// cocokkan apakah nama paket mengandung kata kunci.
// ============================================================
std::vector<Package> searchByName(const std::string& keyword) {
    std::vector<Package> result;
    std::string key = toLower(keyword);

    for (size_t i = 0; i < packages.size(); i++) {      // mulai dari indeks 0
        std::string name = toLower(packages[i].name);  // linear: maju terus
        if (name.find(key) != std::string::npos) {
            result.push_back(packages[i]);
        }
    }
    return result;
}

// ============================================================
// searchByCategory - LINEAR SEARCH
// Memeriksa satu per satu kategori paket sampai data habis.
// ============================================================
std::vector<Package> searchByCategory(const std::string& category) {
    std::vector<Package> result;
    std::string key = toLower(category);

    for (size_t i = 0; i < packages.size(); i++) {
        if (toLower(packages[i].category) == key) {
            result.push_back(packages[i]);
        }
    }
    return result;
}

// ============================================================
// searchByCost - BINARY SEARCH
// Karena data tidak diurutkan berdasarkan biaya, buat salinan
// indeks yang sudah diurutkan (asc), lalu binary search untuk
// menemukan batas bawah (>= minCost) dan batas atas (<= maxCost).
// ============================================================
std::vector<Package> searchByCost(long long minCost, long long maxCost) {
    std::vector<Package> result;
    if (packages.empty()) return result;
    if (minCost > maxCost) std::swap(minCost, maxCost); // biar aman kalau input terbalik

    // Salinan indeks, diurutkan berdasarkan biaya paket
    std::vector<int> idx(packages.size());
    for (size_t i = 0; i < idx.size(); i++) idx[i] = (int)i;
    std::sort(idx.begin(), idx.end(), [](int a, int b) {
        return packages[a].cost < packages[b].cost;
    });

    // --- Binary Search 1: indeks pertama dengan biaya >= minCost ---
    int low = 0, high = (int)idx.size() - 1;
    int start = (int)idx.size();          // default: tidak ada yang cocok
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (packages[idx[mid]].cost >= minCost) {
            start = mid;                  // coba cari lebih ke kiri
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    // --- Binary Search 2: indeks pertama dengan biaya > maxCost ---
    low = 0; high = (int)idx.size() - 1;
    int end = (int)idx.size();
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (packages[idx[mid]].cost > maxCost) {
            end = mid;                    // coba cari lebih ke kiri
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    // Ambil paket dari posisi start sampai end-1, kembalikan urutan aslinya
    for (int i = start; i < end; i++) {
        result.push_back(packages[idx[i]]);
    }
    std::sort(result.begin(), result.end(), [](const Package& a, const Package& b) {
        return a.id < b.id;
    });
    return result;
}
