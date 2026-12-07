
#include "hash_table.hpp"
#include <iostream>

// Menentukan indeks penyimpanan berdasarkan ID paket
int hashFunction(const std::string& id) {
    int key = 0;

    for (char digit : id) {
        key += digit - '0';
    }

    return key % 25;
}

// Memasukkan paket ke dalam Hash Table
void insertHash(HashTable& hashTable, const Package& package) {
    int index = hashFunction(package.id);

    hashTable.table[index].push_back(package);
}

// Mencari paket berdasarkan ID
const Package* searchByID(
    const HashTable& hashTable,
    const std::string& id
) {
    int index = hashFunction(id);

    for (const Package& package : hashTable.table[index]) {
        if (package.id == id) {
            return &package;
        }
    }

    return nullptr;
}

// Memasukkan seluruh data paket ke Hash Table
void initializeHashTable(
    HashTable& hashTable,
    const std::vector<Package>& packages
) {
    for (const Package& package : packages) {
        insertHash(hashTable, package);
    }
}


// Menentukan indeks Hash Table transaksi
static int transactionHashFunction(const std::string& id) {
    unsigned int hash = 0;

    for (unsigned char character : id) {
        hash = (hash * 31 + character) % 25;
    }

    return hash;
}

// Menyimpan transaksi ke Hash Table
void insertTransaction(
    TransactionHashTable& transactionTable,
    const Transaction& transaction
) {
    int index = transactionHashFunction(transaction.transactionID);

    transactionTable.table[index].push_back(transaction);
}

// Mencari transaksi berdasarkan ID transaksi
const Transaction* searchTransaction(
    const TransactionHashTable& transactionTable,
    const std::string& transactionID
) {
    int index = transactionHashFunction(transactionID);

    for (const Transaction& transaction : transactionTable.table[index]) {
        if (transaction.transactionID == transactionID) {
            return &transaction;
        }
    }

    return nullptr;
}
