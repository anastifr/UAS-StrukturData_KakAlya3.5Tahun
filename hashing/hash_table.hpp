#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include "../data/package.hpp"
#include <string>
#include <vector>

// Struktur Hash Table untuk menyimpan data paket
struct HashTable {
    std::vector<Package> table[25];
};

// Fungsi Hash Table
int hashFunction(const std::string& id);

void insertHash(HashTable& hashTable, const Package& package);

const Package* searchByID(
    const HashTable& hashTable,
    const std::string& id
);

// Membuat Hash Table dari seluruh data paket
void initializeHashTable(
    HashTable& hashTable,
    const std::vector<Package>& packages
);


// Struktur data riwayat transaksi
struct Transaction {
    std::string transactionID;
    std::string packageID;
    std::string status;
    std::string history;
};

// Hash Table untuk menyimpan transaksi
struct TransactionHashTable {
    std::vector<Transaction> table[25];
};

// Fungsi untuk menyimpan transaksi
void insertTransaction(
    TransactionHashTable& transactionTable,
    const Transaction& transaction
);

// Fungsi untuk mencari riwayat transaksi
const Transaction* searchTransaction(
    const TransactionHashTable& transactionTable,
    const std::string& transactionID
);


#endif
