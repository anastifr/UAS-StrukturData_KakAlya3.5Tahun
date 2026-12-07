
#ifndef SORTING_H
#define SORTING_H

#include "../data/package.hpp"
#include <vector>

// Mengurutkan paket berdasarkan kategori
void sortByCategory(std::vector<Package>& packages);

// Mengurutkan biaya dari termurah ke termahal
void sortByCostAscending(std::vector<Package>& packages);

// Mengurutkan biaya dari termahal ke termurah
void sortByCostDescending(std::vector<Package>& packages);

#endif
