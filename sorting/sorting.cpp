
#include "sorting.h"
#include <iostream>
#include <string>

using namespace std;

// ==================================================
// SORTING BERDASARKAN KATEGORI (A-Z)
// Menggunakan algoritma Bubble Sort
// ==================================================
void sortByCategory(vector<Package>& packages) {
    int n = packages.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (packages[j].category > packages[j + 1].category) {
                Package temp = packages[j];
                packages[j] = packages[j + 1];
                packages[j + 1] = temp;
            }
        }
    }
}

// ==================================================
// SORTING BIAYA TERMURAH KE TERMAHAL
// Menggunakan algoritma Bubble Sort
// ==================================================
void sortByCostAscending(vector<Package>& packages) {
    int n = packages.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (packages[j].cost > packages[j + 1].cost) {
                Package temp = packages[j];
                packages[j] = packages[j + 1];
                packages[j + 1] = temp;
            }
        }
    }
}

// ==================================================
// SORTING BIAYA TERMAHAL KE TERMURAH
// Menggunakan algoritma Bubble Sort
// ==================================================
void sortByCostDescending(vector<Package>& packages) {
    int n = packages.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (packages[j].cost < packages[j + 1].cost) {
                Package temp = packages[j];
                packages[j] = packages[j + 1];
                packages[j + 1] = temp;
            }
        }
    }
}
