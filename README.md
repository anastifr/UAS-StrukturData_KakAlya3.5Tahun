# UAS-StrukturData_KakAlya3.5Tahun
# FASTTRACK LOGISTICS
### Aplikasi Sistem Logistik dan Ekspedisi
**Proyek Ujian Akhir Semester – Struktur Data**
**Proyek:** FastTrack Logistics 
**Versi Soal:** A


| No. | Nama Anggota | NIM |
|---|---|---|
| 1 | Yafi Khairohid | 251401034 |
| 2 | M.Axel Daffa Ramadhan | 251401061 |
| 3 | Anasti Fitri Ramadhani| 251401064 |
| 4 | Humairo Hendrifa | 251401088 |
| 5 | Echa Yunda Rahayu | 251401106 |

---
## Video Presentasi

Link YouTube: [Masukkan tautan video presentasi di sini]

## Deskripsi Proyek

FastTrack Logistics merupakan aplikasi berbasis bahasa pemrograman C++ yang dirancang untuk menyimulasikan sistem pengelolaan paket dan pengiriman barang.

Aplikasi ini mengimplementasikan berbagai konsep struktur data dan algoritma untuk mengelola data paket, melakukan pencarian dan pengurutan, menyimpan riwayat transaksi, mengelola manifest pengiriman, serta menentukan rute distribusi yang optimal.

Proyek ini dikembangkan sebagai pemenuhan tugas Ujian Akhir Semester mata kuliah Struktur Data dengan menggunakan studi kasus logistik dan ekspedisi Versi A.

Proyek FastTrack Logistics menggunakan konsep *Modular Programming*. Setiap fitur dipisahkan ke dalam file dan folder berdasarkan fungsinya. File `main.cpp` berperan sebagai program utama yang mengintegrasikan seluruh modul, mulai dari pengelolaan data paket, searching, sorting, hashing, shipment, hingga graph dan route optimization.

## Tujuan Proyek

- Mengimplementasikan konsep struktur data dalam permasalahan logistik.
- Menerapkan algoritma pencarian dan pengurutan data.
- Mengelola data paket dan riwayat transaksi menggunakan Hash Table.
- Mengimplementasikan Graph Traversal untuk penelusuran jaringan distribusi.
- Menentukan rute terpendek dan jaringan pengiriman minimum.

## Fitur Aplikasi

Aplikasi FastTrack Logistics memiliki tujuh fitur utama:

| No. | Fitur | Algoritma / Struktur Data |
|---|---|---|
| 1 | Pengurutan Data Paket | Bubble Sort |
| 2 | Pencarian ID Paket dan Riwayat Transaksi | Hash Table |
| 3 | Pencarian Nama, Kategori, dan Biaya | Linear Search dan Binary Search |
| 4 | Manajemen Manifest dan Pengiriman | Array |
| 5 | Penelusuran Jaringan Distribusi | BFS dan DFS |
| 6 | Penentuan Rute Terpendek dan Ongkos Kirim | Dijkstra |
| 7 | Penentuan Jaringan Pengiriman Minimum | Prim's Algorithm (MST) |

## Struktur Folder Proyek

```text
UAS-StrukturData_KakAlya3.5Tahun/
│
├── data/
│   ├── package.cpp
│   └── package.hpp
│
├── hashing/
│   ├── hash_table.cpp
│   ├── hash_table.hpp
│   └── test_hash_table.cpp
│
├── sorting/
│   ├── sorting.cpp
│   ├── sorting.h
│   └── test_sorting.cpp
│
├── shipment/
│   ├── data_logistika.hpp
│   └── logistika.cpp
│
├── graph.cpp
├── graph.hpp
├── search.cpp
├── search.hpp
├── route_optimizer.cpp
├── route_optimizer.hpp
├── main.cpp
└── README.md
```

## Data dan Simulasi

Aplikasi menggunakan data awal sebanyak 20 paket dengan ID 101–120.

Data paket mencakup beberapa kategori, yaitu:
- Elektronik
- Dokumen
- Pakaian
- Makanan

Jaringan distribusi direpresentasikan menggunakan graf berbobot dengan:
- 10 titik distribusi (vertex).
- 16 jalur penghubung (edge).
- Graf tidak berarah.
- Bobot jalur dalam satuan kilometer.

Tarif pengiriman yang digunakan adalah Rp4.000 per kilometer.

## Cara Menjalankan Program

### Persyaratan
Pastikan perangkat telah memiliki:
- GCC / MinGW.
- Visual Studio Code atau terminal yang mendukung C++.
- Git (opsional).

### Kompilasi Program

Buka terminal pada direktori utama proyek, kemudian jalankan:

```bash
g++ -std=c++17 -Wall -Wextra -I. main.cpp data/package.cpp search.cpp sorting/sorting.cpp hashing/hash_table.cpp shipment/logistika.cpp graph.cpp route_optimizer.cpp -o fasttrack.exe
```

### Menjalankan Program

Pada Windows PowerShell:

```powershell
.\fasttrack.exe
```

Setelah program dijalankan, menu utama FastTrack Logistics akan ditampilkan.

## Repository

GitHub Repository:

https://github.com/anastifr/UAS-StrukturData_KakAlya3.5Tahun

---
