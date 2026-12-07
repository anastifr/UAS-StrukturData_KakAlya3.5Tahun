# Ringkasan Presentasi Anggota 5 — Rute, Ongkir, dan MST

**Nama fitur:** Routing Algorithms & Distribution Planning  
**Proyek:** FastTrack Logistics  
**Angka kunci:** jarak 0→9 = 12 km, ongkir ke 9 = Rp48.000, MST = 32 km = Rp128.000

---

## 1. Naskah Presentasi Lisan

Assalamualaikum / selamat siang, Kak dan teman-teman.

Perkenalkan, saya anggota 5. Tanggung jawab saya tiga hal: mencari **jarak terpendek** dari gudang pusat, menghitung **ongkos kirim**, dan menyusun **jaringan distribusi minimum** lewat Minimum Spanning Tree.

Untuk itu saya pakai struktur data **graph**. Graf di aplikasi ini **tak berarah** dan **berbobot**. Ada 10 simpul, dari 0 sampai 9. Simpul 0 adalah Gudang Pusat. Ada 16 sisi. Tiap sisi punya bobot berupa kilometer. Data graf ini sama persis dengan soal, dan disimpan di fungsi `loadOfficialGraph()` supaya Dijkstra, MST, dan fitur anggota lain memakai graf yang sama.

Algoritma pertama saya adalah **Dijkstra**. Saya pilih Dijkstra karena semua bobot positif, dan Dijkstra menghasilkan jarak terpendek dari satu sumber. Sumbernya selalu Vertex 0. User memilih tujuan. Dijkstra memakai array `dist`, array `parent`, dan priority queue berupa min-heap.

Cara kerjanya singkat: mulai dari 0 dengan jarak 0. Ambil simpul berjarak paling kecil dari heap. Perbarui tetangganya kalau lewat simpul itu lebih pendek. Simpan induknya di `parent`. Setelah selesai, saya susun rute dari tujuan balik ke 0, lalu dibalik. Hasilnya rute terurut, misalnya ke Vertex 8: `0 → 1 → 5 → 7 → 8`, jaraknya 13 km.

Setelah jarak terpendek ada, saya hitung ongkir. Rumusnya sederhana: **jarak terpendek dikali Rp4.000 per km**. Contoh ke Vertex 5, jaraknya 7 km, ongkirnya Rp28.000. Yang penting: ongkir **tidak** dihitung dari edge langsung saja. Kalau rute terpendek melewati beberapa kota, yang dipakai adalah hasil Dijkstra. Fungsi `calculateShippingCost()` hanya membaca `distance` dari hasil Dijkstra, jadi Dijkstra tidak dijalankan dua kali.

Algoritma kedua saya adalah **MST dengan Prim**. Ini beda masalah. Dijkstra menjawab “kirim 1 paket ke 1 kota, rute paling hemat”. MST menjawab “bangun jaringan yang menyambung semua kota dengan total kilometer paling sedikit”. Untuk 10 simpul, MST harus punya tepat 9 sisi, tanpa siklus, dan semua simpul terhubung.

Kenapa Prim, bukan Kruskal? Karena graf saya sudah berupa adjacency list, sama seperti Dijkstra. Prim juga memakai min-heap, jadi pola kodenya mirip dan mudah dijelaskan. Kruskal perlu mengurutkan semua sisi dan menambah struktur Union-Find. Untuk proyek ini Prim lebih cocok dengan arsitektur yang sudah ada.

Cara kerja Prim: mulai dari Vertex 0, masukkan semua sisi keluar dari pohon ke heap. Ambil sisi termurah yang menuju kota yang belum masuk pohon. Masukkan kota itu. Ulangi sampai 9 sisi. Kalau heap habis sebelum 9 sisi, berarti graf terputus.

Hasil MST saya totalnya **32 km**. Estimasi biaya jaringan: 32 dikali 4000, yaitu **Rp128.000**. Urutan sisi yang muncul boleh berbeda dari contoh Kakak, asalkan tetap 9 sisi, semua kota terhubung, tidak ada siklus, dan totalnya 32. Itu namanya MST yang valid, karena MST bisa punya lebih dari satu bentuk.

Perbedaan singkat supaya tidak tertukar:

1. **Dijkstra** → rute terpendek ke **satu** tujuan, hasilnya jarak + rute + ongkir.  
2. **MST** → **jaringan** semua kota, hasilnya 9 sisi + total 32 km.  
3. Ongkir memakai hasil Dijkstra, bukan menghitung ulang.

Untuk pembuktian, saya sudah kompilasi program dan menjalankan test otomatis. Semua jarak dari 0 sampai 9 cocok dengan harapan soal. Ongkir cocok. MST 9 sisi, total 32 km, biaya Rp128.000. Kasus tujuan tidak valid, tujuan tak terjangkau, dan sumber sama dengan tujuan juga sudah diuji.

Sekian presentasi dari saya. Terima kasih.

---

## 2. Tanggung Jawab Saya sebagai Anggota 5

| Tugas | Fungsi | Keterangan |
|--|--|--|
| Jarak terpendek | `shortestPath()` | Dijkstra, sumber selalu 0 |
| Ongkir | `calculateShippingCost()` | jarak × Rp4.000 |
| Jaringan minimum | `minimumSpanningTree()` | Prim, mulai dari 0 |
| Menu | `main.cpp` | tampilkan graf, rute, rekap, MST |

Di luar itu, saya **tidak** mengambil alih sorting (anggota 1), paket (anggota 2), hash (anggota 3), atau BFS/DFS (anggota 4).

---

## 3. Penjelasan Graph yang Dipakai

- **Jenis:** undirected weighted graph.
- **Jumlah simpul:** 10 (0–9).
- **Jumlah sisi:** 16.
- **Representasi:** adjacency list `vector<vector<pair<int,int>>>`.
- **Fungsi muat:** `loadOfficialGraph()`.
- **Sumber:** sesuai halaman 4 PDF soal.

Daftar sisi (wajib hafal sebagian):

```text
0-1:4  0-2:6  0-3:5  1-4:7  1-5:3  2-3:2  2-6:8  3-5:6
3-6:4  4-7:5  4-8:9  5-7:4  5-9:10 6-9:3  7-8:2  8-9:6
```

Kata kunci viva: “Satu sisi tak berarah disimpan dua arah di adjacency list, jadi 16 sisi menjadi 32 entri.”

---

## 4. Penjelasan Dijkstra (Versi Presentasi)

Dijkstra mencari jarak terpendek dari **satu sumber** ke banyak simpul, untuk graf **berbobot non-negatif**.

Komponen:

1. `dist[]` — jarak terbaik sementara. Awal: `dist[0]=0`, lainnya ∞.  
2. `parent[]` — simpul sebelumnya, untuk menyusun rute.  
3. **Min-heap** — selalu keluarkan simpul dengan `dist` terkecil.  
4. **Relaksasi** — kalau `dist[u]+w < dist[v]`, perbarui `dist[v]` dan `parent[v]`.

Kenapa bukan BFS? BFS menghitung **banyak langkah**, menganggap semua jalan sama panjang. Di logistik, jalan beda panjang. Jadi BFS salah untuk soal ini.

Contoh angka:

```text
0→1 = 4 km
0→1→5 = 4+3 = 7 km   (lebih baik dari 0→3→5 = 5+6 = 11)
0→1→5→7→8 = 4+3+4+2 = 13 km
```

Tabel jarak yang harus bisa Anda sebut cepat:

```text
0:0  1:4  2:6  3:5  4:11  5:7  6:9  7:11  8:13  9:12
```

---

## 5. Penjelasan Ongkir

```text
Ongkir = Jarak Terpendek × Rp4.000
```

| Tujuan | Jarak | Ongkir |
|--|--|--|
| 1 | 4 km | Rp16.000 |
| 2 | 6 km | Rp24.000 |
| 3 | 5 km | Rp20.000 |
| 4 | 11 km | Rp44.000 |
| 5 | 7 km | Rp28.000 |
| 6 | 9 km | Rp36.000 |
| 7 | 11 km | Rp44.000 |
| 8 | 13 km | Rp52.000 |
| 9 | 12 km | Rp48.000 |

Poin aman saat ditanya: “Ongkir selalu memakai hasil Dijkstra, tidak menghitung ulang, dan tidak memakai bobot edge langsung saja.”

---

## 6. Penjelasan MST

MST = pohon yang menyemua simpul dengan total bobot minimum.

- Simpul: 10 → sisi: **9**.  
- Tanpa siklus.  
- Total harapan: **32 km**.  
- Estimasi: **Rp128.000**.

Prim dipilih karena:

1. Cocok dengan adjacency list.  
2. Mirip Dijkstra (heap), hemat penjelasan.  
3. Tanpa Union-Find.

Contoh satu solusi sah:

```text
0-1=4, 1-5=3, 5-7=4, 7-8=2, 0-3=5,
3-2=2, 3-6=4, 6-9=3, 7-4=5  → total 32
```

Kalau program menampilkan sisi lain dengan total 32, itu **tetap benar**.

---

## 7. Panduan Demo Langkah demi Langkah

### Persiapan

```text
g++ -std=c++17 -O2 -o fasttrack.exe main.cpp route_optimizer.cpp graph.cpp
.\fasttrack.exe
```

### Demo 1 — Lihat graf (menu 1)

1. Jalankan program.  
2. Pilih `1`.  
3. Tunjukkan 10 baris adjacency.  
4. Sebutkan: 16 sisi, tak berarah, bobot km.

### Demo 2 — Dijkstra + ongkir (menu 2)

1. Pilih `2`.  
2. Masukkan `4`.  
3. Harap muncul: rute `0 -> 1 -> 4`, jarak 11 km, ongkir Rp44.000.  
4. Ulang menu 2, masukkan `8`.  
5. Harap: rute `0 -> 1 -> 5 -> 7 -> 8` (atau rute sah bobot 13), jarak 13 km, ongkir Rp52.000.

### Demo 3 — Rekap semua (menu 3)

1. Pilih `3`.  
2. Tunjukkan tabel 0–9.  
3. Cocokkan dengan soal: 4/6/5/11/7/9/11/13/12 dan ongkirnya.

### Demo 4 — MST (menu 4)

1. Pilih `4`.  
2. Tunjukkan 9 sisi.  
3. Sebut total 32 km dan Rp128.000.  
4. Sebut: jumlah sisi harus 9.

### Demo 5 — Kasus khusus

1. Menu 2, masukkan `10` → “Vertex tujuan tidak valid.”  
2. Menu 2, masukkan `0` → rute `0`, jarak 0, ongkir Rp0.  
3. (Unit test) graf terputus → unreachable / MST tidak valid.

### Demo 6 — Test otomatis (opsional tapi kuat)

```text
g++ -std=c++17 -O2 -o test_route_optimizer.exe test_route_optimizer.cpp route_optimizer.cpp graph.cpp
.\test_route_optimizer.exe
```

Tunjukkan baris `SEMUA TES LULUS`.

---

## 8. Output Program yang Diharapkan

### Menu 2 → tujuan 4

```text
Vertex tujuan  : 4
Rute terpendek : 0 -> 1 -> 4
Total jarak    : 11 km
Tarif per km   : Rp4.000
Ongkir kirim   : Rp44.000
```

### Menu 3 (cuplikan)

```text
  5    | 7          | Rp28.000
  9    | 12         | Rp48.000
```

### Menu 4 (cuplikan)

```text
Jumlah sisi   : 9 (harusnya 9)
Total jarak   : 32 km
Estimasi biaya operasional: Rp128.000
```

---

## 9. Poin Penting Saat Presentasi

1. **Jangan tertukar:** Dijkstra = 1 tujuan; MST = semua kota.  
2. Sumber Dijkstra **selalu 0**.  
3. Ongkir = jarak terpendek × 4000, **bukan** edge langsung.  
4. MST **9 sisi**, total **32 km**.  
5. Urutan sisi MST boleh beda, total wajib 32.  
6. BFS **tidak** dipakai untuk jarak berbobot.  
7. Prim dipilih karena adjacency list + heap, bukan karena Kruskal salah.  
8. Tunjukkan test lulus, jangan hanya klaim.  
9. Sebut nama file: `route_optimizer.cpp`, `graph.cpp`, `main.cpp`.  
10. Kalau lupa angka: hafal 4,6,5,11,7,9,11,13,12 dan 32/128000.

---

## 10. 20+ Pertanyaan Kemungkinan + Jawaban Singkat

**Q1. Kenapa tidak pakai BFS?**  
Karena graf berbobot. BFS hanya menghitung hop, bukan kilometer.

**Q2. Kenapa Dijkstra tidak pakai bobot negatif?**  
Karena bobot di soal semua positif. Kalau negatif, Dijkstra bisa salah.

**Q3. Apa isi `parent`?**  
Simpul sebelumnya pada jalur terbaik; untuk menyusun rute.

**Q4. Bagaimana rute ditampilkan dari 0 ke tujuan?**  
Telusuri `parent` dari tujuan ke 0, lalu `reverse`.

**Q5. Kalau user masukkan vertex 11?**  
Ditolak: tujuan harus 0–9.

**Q6. Kalau tujuan = 0?**  
Jarak 0, rute hanya `[0]`, ongkir Rp0.

**Q7. Apa arti `unreachable`?**  
Simul ada tapi tidak ada jalur dari 0 (graf terputus).

**Q8. Kenapa ongkir tidak menjalankan Dijkstra lagi?**  
Karena `distance` sudah ada di hasil; hindari duplikasi.

**Q9. Ongkir ke 6 berapa?**  
9 × 4000 = Rp36.000.

**Q10. Jarak 0 ke 9 berapa?**  
12 km. Contoh rute: `0→3→6→9`.

**Q11. Berapa sisi MST?**  
V−1 = 9 sisi.

**Q12. Total MST?**  
32 km. Estimasi Rp128.000.

**Q13. Kenapa Prim?**  
Adjacency list + min-heap, selaras Dijkstra, tanpa Union-Find.

**Q14. Prim dan Kruskal hasilnya sama?**  
Total bobot sama (32), bentuk sisi bisa beda.

**Q15. Bagaimana MST menghindari siklus?**  
Hanya menerima sisi ke simpul yang belum `inTree`.

**Q16. Beda MST dan TSP?**  
MST kumpulan sisi penghubung; TSP urutan kunjungan semua kota.

**Q17. Kalau graf terputus, MST?**  
Tidak bisa 9 sisi → dinyatakan tidak valid.

**Q18. Kompleksitas Dijkstra?**  
O((V+E) log V).

**Q19. Kompleksitas Prim?**  
O((V+E) log V).

**Q20. Di mana kode algoritma?**  
`route_optimizer.cpp`, deklarasi di `route_optimizer.hpp`, graf di `graph.cpp`.

**Q21. Boleh ganti bobot soal?**  
Tidak. Wajib persis 16 sisi sesuai PDF.

**Q22. Kalau ada dua rute sama panjang?**  
Dijkstra boleh pilih salah satu; jarak tetap benar.

**Q23. Kenapa `long long`?**  
Cegah overflow, aman untuk perluasan.

**Q24. Bukti sudah dites?**  
Unit test semua PASS: jarak, ongkir, 9 sisi, total 32, kasus invalid.

**Q25. Kalau anggota 4 tambah BFS/DFS?**  
Pakai `Graph` yang sama; jangan buat graf baru.

---

## 11. Kalimat Penutup Opsional

“Jadi intinya, anggota 5 menjawab dua pertanyaan bisnis: *berapa ongkir ke kota X?* dengan Dijkstra, dan *berapa biaya membangun jaringan yang menyambung semua cabang?* dengan MST. Terima kasih.”

---

## 12. File Terkait

| File | Isi |
|--|--|
| `graph.hpp` / `graph.cpp` | Kelas Graph + graf resmi |
| `route_optimizer.hpp` / `route_optimizer.cpp` | Dijkstra, ongkir, Prim |
| `main.cpp` | Menu Bahasa Indonesia |
| `test_route_optimizer.cpp` | Test validasi |
| `docs/anggota-5/PANDUAN_BELAJAR_ANGGOTA_5.md` | Panduan belajar lengkap |
| `docs/anggota-5/RINGKASAN_PRESENTASI_ANGGOTA_5.md` | Dokumen ini |
