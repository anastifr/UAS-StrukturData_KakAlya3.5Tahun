#ifndef SEARCH_HPP
#define SEARCH_HPP

// ============================================================
// Member 2 - Package Data Management & Searching
// Deklarasi fitur pencarian: nama, kategori, rentang biaya
// Topik: Searching (Linear Search + Binary Search)
// ============================================================

#include "data/package.hpp"
#include <string>
#include <vector>

// Pencarian berdasarkan nama barang (substring, tidak peka huruf besar/kecil).
// Algoritma: Linear Search.
std::vector<Package> searchByName(const std::string& keyword);

// Pencarian berdasarkan kategori (harus sama, tidak peka huruf besar/kecil).
// Algoritma: Linear Search.
std::vector<Package> searchByCategory(const std::string& category);

// Pencarian berdasarkan rentang biaya (cost >= minCost dan cost <= maxCost).
// Algoritma: Binary Search pada salinan data yang sudah diurutkan per biaya.
std::vector<Package> searchByCost(long long minCost, long long maxCost);

#endif
