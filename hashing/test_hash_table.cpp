
#include "hash_table.hpp"
#include <iostream>

using namespace std;

int main() {
    // Memuat database paket
    loadPackages();

    cout << "====================================\n";
    cout << "   PENGUJIAN HASH TABLE FASTTRACK\n";
    cout << "====================================\n";

    // Pengujian Hash Table Paket
    HashTable hashTable;
    initializeHashTable(hashTable, getPackages());

    cout << "\n1. Pengujian pencarian paket ID 101\n";

    const Package* found = searchByID(hashTable, "101");

    if (found != nullptr) {
        cout << "BERHASIL: Paket ditemukan\n";
        cout << "ID       : " << found->id << endl;
        cout << "Nama     : " << found->name << endl;
        cout << "Kategori : " << found->category << endl;
        cout << "Biaya    : Rp" << found->cost << endl;
    } else {
        cout << "GAGAL: Paket tidak ditemukan\n";
    }

    // Pengujian ID yang tidak tersedia
    cout << "\n2. Pengujian ID yang tidak tersedia\n";

    const Package* notFound = searchByID(hashTable, "999");

    if (notFound == nullptr) {
        cout << "BERHASIL: Paket tidak ditemukan\n";
    } else {
        cout << "GAGAL: Paket seharusnya tidak ditemukan\n";
    }

    // Pengujian riwayat transaksi
    cout << "\n3. Pengujian riwayat transaksi\n";

    TransactionHashTable transactionTable;

    Transaction transaction;
    transaction.transactionID = "TRX001";
    transaction.packageID = "101";
    transaction.status = "Dalam Pengiriman";
    transaction.history = "Paket telah diterima kurir";

    insertTransaction(transactionTable, transaction);

    const Transaction* history =
        searchTransaction(transactionTable, "TRX001");

    if (history != nullptr) {
        cout << "BERHASIL: Transaksi ditemukan\n";
        cout << "ID Transaksi : " << history->transactionID << endl;
        cout << "ID Paket     : " << history->packageID << endl;
        cout << "Status       : " << history->status << endl;
        cout << "Riwayat      : " << history->history << endl;
    } else {
        cout << "GAGAL: Transaksi tidak ditemukan\n";
    }

    cout << "\n====================================\n";
    cout << "       PENGUJIAN SELESAI\n";
    cout << "====================================\n";

    return 0;
}

