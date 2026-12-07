# Panduan Belajar Anggota 5: Rute Terpendek, Ongkir, dan MST

**Proyek:** FastTrack Logistics — Aplikasi Sistem Logistik dan Ekspedisi  
**Anggota:** 5 (Routing Algorithms & Distribution Planning)  
**Fungsi utama:** `shortestPath()`, `calculateShippingCost()`, `minimumSpanningTree()`

Dokumen ini menjelaskan konsep, simulasi manual, dan kode nyata di repositori supaya kamu bisa menjelaskan sendiri saat ujian.

---

## 1. Pengenalan Graph (Graf)

**Graph** adalah struktur data berupa kumpulan **simpul** (vertex/node) dan **sisi** (edge) yang menghubungkan simpul.

Contoh di proyek ini:

- Simpul: kota/lokasi, bernomor `0` sampai `9`.
- Sisi: jalan antar kota, punya **bobot** berupa jarak kilometer.

Analogi logistik:

- Simpul = gudang pusat, cabang, atau kota tujuan.
- Sisi = rute jalan antar kota.
- Bobot = panjang rute (km).

Graf bisa:

- **Berarah** (A→B belum tentu B→A).
- **Tak berarah** (A—B berarti dua arah, dipakai di ujian ini).
- **Berbobot** (tiap sisi punya angka) atau **tak berbobot**.

---

## 2. Weighted Graph dan Undirected Graph

### 2.1 Undirected (tak berarah)

Sisi `0 -- 1 : 4` berarti bisa ditempuh `0→1` maupun `1→0`, bobot sama.

Di kode, satu sisi tak berarah disimpan **dua kali**:

```cpp
adj[u].push_back({v, w});
adj[v].push_back({u, w});
```

16 sisi resmi → 32 entri di adjacency list.

### 2.2 Weighted (berbobot)

Bobot di sini = jarak km. Semua sisi berbobot positif → **Dijkstra aman** dipakai.

Kalau ada bobot negatif, Dijkstra bisa salah → pakai Bellman-Ford (di luar lingkup ujian).

---

## 3. Representasi Graph di Proyek

Representasi: **adjacency list** (daftar tetangga).

```cpp
// graph.hpp
class Graph {
    int n;
    std::vector<std::vector<std::pair<int, int>>> adj;
    // adj[u] = daftar {v, bobot} tetangga u
};
```

Kenapa adjacency list?

| | Adjacency List | Adjacency Matrix |
|--|--|--|
| Memori untuk graf jarang | O(V+E) | O(V²) |
| Iterasi tetangga | O(degree) | O(V) |
| Graf 10 simpul, 16 sisi | ringan | juga oke, tapi list lebih umum |

Graf resmi dimuat oleh `loadOfficialGraph()`:

```cpp
void Graph::loadOfficialGraph() {
    n = NUM_VERTICES; // 10
    adj.assign(n, {});
    addEdge(0, 1, 4);
    addEdge(0, 2, 6);
    addEdge(0, 3, 5);
    addEdge(1, 4, 7);
    addEdge(1, 5, 3);
    addEdge(2, 3, 2);
    addEdge(2, 6, 8);
    addEdge(3, 5, 6);
    addEdge(3, 6, 4);
    addEdge(4, 7, 5);
    addEdge(4, 8, 9);
    addEdge(5, 7, 4);
    addEdge(5, 9, 10);
    addEdge(6, 9, 3);
    addEdge(7, 8, 2);
    addEdge(8, 9, 6);
}
```

16 sisi, bobot tidak diubah. Graph yang sama dipakai Dijkstra dan MST.

---

## 4. Konsep Shortest Path (Jarak Terpendek)

**Shortest path** = jalur dari sumber ke tujuan dengan **jumlah bobot minimum**.

Di proyek ini:

- Sumber **selalu Vertex 0** (Gudang Pusat).
- Tujuan dipilih pengguna (0–9).
- Bobot = jarak km.

Penting:

- Bukan BFS biasa. BFS hanya menghitung **jumlah langkah** (hop), menganggap semua sisi sama panjang.
- Graf ini **berbobot**, jadi hop terpendek ≠ jarak terpendek.
- Contoh: ke Vertex 4 lewat `0→1→4` = 4+7 = **11 km**. Tidak ada jalur 1-hop ke 4 dari 0.

---

## 5. Algoritma Dijkstra — Langkah demi Langkah

Dijkstra menemukan jarak terpendek dari **satu sumber** ke **semua simpul**.

Intuisi: selalu “mengunjungi” simpul yang jaraknya sudah **terkecil dulu**, lalu santai (relaksasi) tetangganya.

### Langkah umum

1. Set semua `dist = ∞`, `dist[sumber] = 0`, `parent = -1`.
2. Masukkan `(0, sumber)` ke **priority queue** (min-heap).
3. Ambil simpul `u` dengan `dist` terkecil dari heap.
4. Untuk tiap tetangga `v` dengan bobot `w`:
   - Kalau `dist[u] + w < dist[v]`:
     - `dist[v] = dist[u] + w`
     - `parent[v] = u`
     - push `(dist[v], v)` ke heap
5. Ulangi sampai heap kosong.
6. Rekonstruksi jalur: dari tujuan ikuti `parent` sampai sumber, lalu balik.

Catatan “entry usang”: heap boleh berisi versi `dist` lama. Cek dulu:

```cpp
if (d > dist[u]) continue; // buang entri basi
```

---

## 6. Variabel dan Struktur Data Dijkstra di Kode

| Variabel | Tipe | Peran |
|--|--|--|
| `dist` | `vector<long long>` | Jarak terbaik sementara dari 0 |
| `parent` | `vector<int>` | Simpul sebelumnya di jalur terbaik (untuk rekonstruksi) |
| `pq` | `priority_queue<pair<ll,int>, greater<>>` | Min-heap (jarak, simpul) |
| `INF` | `long long max` | Penanda “belum terjangkau” |
| `route` | `vector<int>` | Hasil rekonstruksi, mis. `0→3→6→9` |

Mengapa `long long`? Jarak kecil di ujian, tapi aman dari overflow kalau bobot besar.

Mengapa min-heap? Dijkstra butuh simpul berjarak **paling kecil** duluan → `std::greater` membuat prioritas terkecil di atas.

---

## 7. Simulasi Manual Dijkstra (Graf Resmi)

Sumber = 0. Init: `dist = [0, ∞, ∞, ∞, ∞, ∞, ∞, ∞, ∞, ∞]`, semua `parent = -1`.

### Iterasi penting (ringkas)

**Ambil 0 (dist 0):**

- ke 1: 0+4=4 → `dist[1]=4`, `parent[1]=0`
- ke 2: 0+6=6 → `dist[2]=6`, `parent[2]=0`
- ke 3: 0+5=5 → `dist[3]=5`, `parent[3]=0`

**Ambil 1 (dist 4):**

- ke 4: 4+7=11 → `dist[4]=11`, `parent[4]=1`
- ke 5: 4+3=7 → `dist[5]=7`, `parent[5]=1`

**Ambil 3 (dist 5):**

- ke 2: 5+2=7 > 6 → tidak update
- ke 5: 5+6=11 > 7 → tidak update
- ke 6: 5+4=9 → `dist[6]=9`, `parent[6]=3`

**Ambil 2 (dist 6):**

- ke 6: 6+8=14 > 9 → tidak update

**Ambil 5 (dist 7):**

- ke 7: 7+4=11 → `dist[7]=11`, `parent[7]=5`
- ke 9: 7+10=17 → `dist[9]=17`, `parent[9]=5` (nanti bisa kalah)

**Ambil 6 (dist 9):**

- ke 9: 9+3=12 < 17 → `dist[9]=12`, `parent[9]=6`  ← perbaikan!

**Ambil 4 (dist 11)** dan **7 (dist 11):**

- 4→7: 11+5=16 > 11 → no
- 4→8: 11+9=20 → `dist[8]=20`, `parent[8]=4` (sementara)
- 7→8: 11+2=13 < 20 → `dist[8]=13`, `parent[8]=7`

**Ambil 9 (dist 12)** lalu **8 (dist 13):** tidak menurunkan lagi.

### Hasil akhir dist

```text
0:0  1:4  2:6  3:5  4:11  5:7  6:9  7:11  8:13  9:12
```

Sesuai tabel harapan ujian.

### Contoh rekonstruksi ke 8

`parent[8]=7`, `parent[7]=5`, `parent[5]=1`, `parent[1]=0`

Jalur: `0 → 1 → 5 → 7 → 8`  
Jarak: 4+3+4+2 = **13 km** ✓

---

## 8. Penjelasan Implementasi `shortestPath()`

```cpp
ShortestPathResult shortestPath(const Graph& g, int destination) {
    ShortestPathResult result;
    result.destination = destination;

    const int n = g.numVertices();
    if (destination < 0 || destination >= n) {
        result.valid = false;          // tujuan di luar 0..9
        return result;
    }
    // ... init dist, parent, pq ...
    dist[0] = 0;
    pq.push({0, 0});                   // sumber selalu 0

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;     // buang entri basi

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {   // relaksasi
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[destination] == INF) {
        result.unreachable = true;     // ada tapi tidak terjangkau
        return result;
    }

    // rekonstruksi dari tujuan ke 0, lalu reverse
    for (int cur = destination; cur != -1; cur = parent[cur])
        path.push_back(cur);
    reverse(...);

    result.valid = true;
    result.distance = dist[destination];
    result.route = path;
    return result;
}
```

### Kasus khusus

| Kasus | Perlakuan |
|--|--|
| Tujuan 10 / -1 / non-angka | `valid=false`, pesan “tidak valid” |
| Tujuan = 0 | rute `[0]`, jarak 0, ongkir Rp0 |
| Tak terjangkau | `unreachable=true` (uji dengan graf terputus) |
| Normal | `valid=true`, rute + jarak diisi |

---

## 9. Penjelasan `calculateShippingCost()`

```cpp
const long long TARIF_PER_KM = 4000;

long long calculateShippingCost(const ShortestPathResult& path) {
    if (!path.valid || path.distance < 0) return -1;
    return path.distance * TARIF_PER_KM;
}
```

Formula:

```text
Ongkir = Jarak Terpendek × Rp4.000
```

Desain:

- **Tidak** menjalankan Dijkstra lagi → hemat, tidak duplikasi.
- Hasil `shortestPath()` sudah membawa `distance`.
- Kalau `!valid`, kembalikan `-1` (penanda error).

---

## 10. Contoh Perhitungan Ongkir

| Tujuan | Jarak | × 4000 | Ongkir |
|--|--|--|--|
| 1 | 4 km | 4×4000 | Rp16.000 |
| 3 | 5 km | 5×4000 | Rp20.000 |
| 5 | 7 km | 7×4000 | Rp28.000 |
| 6 | 9 km | 9×4000 | Rp36.000 |
| 9 | 12 km | 12×4000 | Rp48.000 |

Peringatan penting untuk viva:

> Ongkir **bukan** `bobot_edge_langsung × 4000`.  
> Ke Vertex 4: edge langsung 0–1–4 memang 11 km; tetapi yang dipakai tetap **jarak terpendek hasil Dijkstra**.  
> Kalau ada jalur lebih pendek lewat 2–3 simpul, yang dipakai itu.

---

## 11. Konsep Minimum Spanning Tree (MST)

**MST** = kumpulan sisi yang:

1. Menghubungkan **semua simpul**.
2. **Tanpa siklus** (pohon).
3. **Total bobot minimum**.

Konteks logistik:

- Dijkstra: “kirim 1 paket ke 1 kota, rute paling hemat.”
- MST: “bangun jaringan fiber/jalan yang menyambung semua cabang dengan total km paling sedikit.”

Untuk V simpul, MST selalu punya **tepat V−1 sisi** (di sini: 9 sisi).

Banyak MST mungkin dengan total sama (32 km) — urutan/sisi boleh beda selama valid.

---

## 12. Kenapa Prim (bukan Kruskal)?

**Prim** dipilih karena:

1. Graph sudah berupa **adjacency list** → sama seperti Dijkstra.
2. Prim juga pakai **min-heap**, pola kode mirip Dijkstra (mudah dijelaskan penguji).
3. Kruskal butuh **urutkan semua sisi** + **Union-Find** → struktur tambahan, padahal V=10, E=16 kecil, tapi arsitektur jadi lebih rapuh untuk integrasi anggota lain.
4. Mulai dari Vertex 0 = gudang pusat → alami untuk “jaringan distribusi dari pusat”.

Keduanya menghasilkan MST valid dengan bobot sama; pilihan algoritma bukan soal “benar-salah”, tapi **kesesuaian arsitektur**.

### Prim — ide

1. Mulai dari 0, tandai sudah di pohon.
2. Push semua sisi keluar dari pohon ke min-heap.
3. Ambil sisi termurah yang menuju simpul **belum** di pohon.
4. Masukkan simpul itu, ulangi.
5. Berhenti setelah V−1 sisi, atau heap habis (→ graf terputus).

Cek `if (inTree[v]) continue;` mencegah siklus.

---

## 13. Simulasi Manual MST (Salah Satu Solusi Valid)

Mulai pohon = `{0}`. Ambil sisi termurah keluar dari pohon:

1. `0–1 = 4` → pohon `{0,1}`, total 4  
2. `1–5 = 3` → `{0,1,5}`, total 7  
3. `5–7 = 4` → +7, total 11  
4. `7–8 = 2` → +8, total 13  
5. `0–3 = 5` → +3, total 18  
6. `3–2 = 2` → +2, total 20  
7. `3–6 = 4` → +6, total 24  
8. `6–9 = 3` → +9, total 27  
9. `5–4` tidak; `7–4 = 5` → +4, total **32**

Sisi terpilih (9):

```text
0-1=4, 1-5=3, 5-7=4, 7-8=2, 0-3=5,
3-2=2, 3-6=4, 6-9=3, 7-4=5
```

Total **32 km**. Estimasi: 32 × 4000 = **Rp128.000**.

Catatan: daftar sisi di program bisa berbeda urutan (mis. `0-1, 1-5, 5-7, ...`) tetapi total tetap 32 dan tetap pohon yang sah.

---

## 14. Penjelasan Implementasi `minimumSpanningTree()`

```cpp
MSTResult minimumSpanningTree(const Graph& g) {
    // inTree[v] = simpul v sudah dalam pohon
    inTree[0] = true;
    for (auto [v, w] : adj[0])
        pq.push({w, 0, v});            // (bobot, dari, ke)

    int edgesTaken = 0;
    while (edgesTaken < n - 1 && !pq.empty()) {
        auto [w, u, v] = pq.top(); pq.pop();
        if (inTree[v]) continue;       // sudah di pohon → lewati (anti siklus)

        inTree[v] = true;
        edges.push_back({u, v});
        weights.push_back(w);
        totalWeight += w;
        ++edgesTaken;

        for (auto [x, wx] : adj[v])
            if (!inTree[x])
                pq.push({wx, v, x});   // sisi keluar dari pohon baru
    }

    if (edgesTaken != n - 1) {
        valid = false;                 // graf terputus
        // bersihkan hasil
    }
    valid = true;
}
```

### Detil penting

- Heap menyimpan **sisi**, bukan hanya simpul → kita tahu sisi mana yang dipilih untuk ditampilkan.
- `inTree[v]` mencegah siklus tanpa Union-Find.
- `edgesTaken != 9` → graf tidak terhubung → `valid=false`.
- Bobot diakumulasi → total + estimasi biaya `totalWeight × 4000`.

---

## 15. Perbedaan Dijkstra vs MST

| | Dijkstra | MST (Prim) |
|--|--|--|
| Masalah | Jalur terpendek **satu sumber → satu/semua tujuan** | Jaringan menyambung **semua simpul** |
| Output | Satu jalur (atau array jarak) + induk | **V−1 sisi**, total bobot |
| Bentuk | Bisa lewat simpul lebih dari sekali lintas jalur berbeda | **Pohon** (tanpa siklus) |
| Bobot dijumlahkan | Sepanjang **satu rute** | **Semua sisi pohon** |
| Analogi logistik | Ongkir 1 paket ke 1 kota | Biaya membangun jaringan antar cabang |
| Sumber | Selalu 0 | Bisa mulai 0 (Prim) |
| Kesalahan umum | Pakai BFS | Mengira MST = rute kunjungan semua kota (TSP) |

MST **bukan** urutan kunjungan (bukan Traveling Salesman). MST hanya kumpulan sisi penghubung.

---

## 16. Kompleksitas Waktu dan Ruang

Misal V = simpul, E = sisi.

| Algoritma | Waktu | Ruang | Catatan |
|--|--|--|--|
| Dijkstra + binary heap | O((V+E) log V) | O(V+E) | Implementasi proyek |
| Prim + binary heap | O((V+E) log V) | O(V+E) | Sama seperti di kode |
| Kruskal | O(E log E) | O(V+E) | Butuh sort + Union-Find |
| BFS (hop) | O(V+E) | O(V) | Tidak cocok untuk bobot jarak |

Untuk ujian (V=10, E=16): semua instan. Yang diuji paham **bentuk** kompleksitas.

Adjacency list sendiri: O(V+E) memori.

---

## 17. Kelebihan dan Keterbatasan

### Kelebihan implementasi ini

- Dijkstra + Prim pakai **heap yang sama**, mudah dipelajari berdampingan.
- Ongkir **tidak menghitung ulang** Dijkstra.
- Kasus invalid / unreachable / sumber=tujuan ditangani eksplisit.
- Graf resmi di satu tempat (`loadOfficialGraph`) → konsisten dengan anggota lain.
- Deteksi graf terputus di MST.

### Keterbatasan / yang di luar scope

- Dijkstra sekali per tujuan (bukan all-pairs sekali jalan); menu rekap memanggil per vertex — cukup untuk V=10.
- Tidak ada bobot negatif (memang tidak ada di soal).
- Tidak ada penyimpanan ke file / database (anggota lain).
- BFS/DFS anggota 4 belum ada di repo saat branch ini dibuat; `Graph` disiapkan agar bisa dipakai bersama.
- Kalau ada **lebih dari satu MST** dengan bobot sama, program menampilkan **satu** solusi sah.

---

## 18. Cuplikan Kode Nyata dari Repositori

### Header hasil Dijkstra

```cpp
struct ShortestPathResult {
    bool valid = false;
    bool unreachable = false;
    int destination = -1;
    long long distance = -1;
    std::vector<int> route;
};
```

### Konstanta tarif

```cpp
const long long TARIF_PER_KM = 4000;
```

### Loop Dijkstra (inti)

```cpp
while (!pq.empty()) {
    long long d = pq.top().first;
    int u = pq.top().second;
    pq.pop();
    if (d > dist[u]) continue;
    for (const auto& edge : adj[u]) {
        int v = edge.first;
        int w = edge.second;
        if (dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
            parent[v] = u;
            pq.push({dist[v], v});
        }
    }
}
```

---

## 19. Minimalisasi: 20+ Pertanyaan Asisten Lab + Jawaban

### Dijkstra & rute

**1. Kenapa Dijkstra, bukan BFS?**  
Karena sisi berbobot. BFS menghitung jumlah langkah, bukan jumlah kilometer. Dijkstra memakai bobot saat relaksasi.

**2. Kenapa sumber selalu Vertex 0?**  
Soal menetapkan 0 sebagai Gudang Pusat. Semua pengiriman berangkat dari pusat.

**3. Apa arti `parent[v] = u`?**  
Jalur terbaik ke `v` datang dari `u`. Dipakai untuk menyusun rute setelah selesai.

**4. Bagaimana rute ditampilkan terurut?**  
Dari tujuan ikuti `parent` ke 0 (mendapat urutan terbalik), lalu `reverse`.

**5. Kenapa `if (d > dist[u]) continue`?**  
Heap bisa menyimpan salinan `dist` lama. Entri itu basi dan harus dibuang.

**6. Apa itu `INF`?**  
Penanda jarak belum pernah diupdate = simpul belum terjangkau.

**7. Kalau tujuan = sumber (0 ke 0)?**  
`dist[0]=0` diawal, rute = `[0]`, jarak 0, ongkir Rp0.

**8. Vertex 10 ditulis user?**  
`destination >= n` → `valid=false`, pesan vertex tidak valid.

**9. Simpul terputus dari 0?**  
`dist` tetap INF → `unreachable=true`.

**10. Kenapa priority queue min-heap?**  
Dijkstra butuh selalu proses simpul berjarak terkecil → `std::greater`.

**11. Apakah Dijkstra menghasilkan jalur unik?**  
Tidak selalu. Kalau ada dua jalur bobot sama, bisa saja salah satu dipilih; jarak tetap benar.

**12. Berapa kompleksitas Dijkstra di sini?**  
O((V+E) log V) dengan binary heap.

**13. Kenapa bukan pakai edge langsung untuk ongkir?**  
Soal meminta **jarak terpendek**. Edge langsung bisa lebih panjang (atau tidak ada) dibanding jalur multi-hop.

**14. Contoh rute ke 9?**  
`0 → 3 → 6 → 9` = 5+4+3 = 12 km. (Bisa juga jalur lain bobot 12.)

**15. Kenapa `long long` untuk jarak?**  
Cegah overflow dan siap untuk perluasan bobot besar.

### Ongkir

**16. Rumus ongkir?**  
`jarak_terpendek × 4000`.

**17. Ongkir ke 5 berapa?**  
7 km × 4000 = Rp28.000.

**18. Kenapa fungsi ongkir tidak memanggil Dijkstra lagi?**  
Hasil jarak sudah ada di `ShortestPathResult.distance` → hindari perhitungan ganda.

**19. Kalau path tidak valid, ongkir berapa?**  
Dikembalikan `-1` sebagai penanda error.

**20. Kenapa tarif ditulis konstanta?**  
Satu sumber kebenaran; ganti tarif cukup ubah `TARIF_PER_KM`.

### MST

**21. Berapa sisi MST untuk 10 simpul?**  
Tepat 9 (V−1), selama graf terhubung.

**22. Total bobot MST harapan?**  
32 km. Estimasi 32×4000 = Rp128.000.

**23. Kenapa pilih Prim?**  
Adjacency list + min-heap sama seperti Dijkstra; tanpa Union-Find tambahan.

**24. Bagaimana MST mencegah siklus?**  
Hanya menerima sisi yang menuju simpul `inTree[v]==false`.

**25. Apakah MST harus sama persis dengan contoh soal?**  
Tidak. Yang wajib: 9 sisi, 10 simpul terhubung, tanpa siklus, total 32 km.

**26. Apa bedanya MST dan Dijkstra?**  
MST meminimalkan total panjang **jaringan semua simpul**. Dijkstra meminimalkan **satu rute** dari sumber.

**27. Kalau graf terputus?**  
Prim tidak bisa ambil V−1 sisi → `valid=false`.

**28. Apakah MST = rute kunjungan semua kota (TSP)?**  
Bukan. MST kumpulan sisi; tidak menentukan urutan kunjungan.

**29. Kenapa heap Prim menyimpan (bobot, u, v)?**  
Supaya program tampilkan sisi `u–v` yang dipilih, bukan hanya total.

**30. Kompleksitas Prim?**  
O((V+E) log V) dengan binary heap.

### Integrasi & praktis

**31. File mana berisi algoritma?**  
`route_optimizer.cpp` / `route_optimizer.hpp`. Graf: `graph.cpp` / `graph.hpp`. Menu: `main.cpp`.

**32. Bagaimana cara menjalankan?**  
`g++ -std=c++17 -O2 -o fasttrack.exe main.cpp route_optimizer.cpp graph.cpp` lalu `.\fasttrack.exe`.

**33. Bagaimana cara uji otomatis?**  
`g++ ... -o test_route_optimizer.exe test_route_optimizer.cpp route_optimizer.cpp graph.cpp` lalu jalankan; semua `[PASS]` = lulus.

**34. Kalau anggota 4 menambah BFS/DFS?**  
Pakai `Graph` yang sama; jangan buat adjacency list kedua.

**35. Boleh ubah bobot resmi?**  
Tidak. 16 sisi dan bobot wajib persis sesuai PDF halaman 4.

---

## 20. Checklist Paham Sebelum Ujian

- [ ] Bisa gambarkan adjacency list untuk 0 dan 3.
- [ ] Bisa hitung manual jarak 0→9 = 12.
- [ ] Bisa sebut 3 perbedaan Dijkstra vs MST.
- [ ] Bisa jelaskan kenapa bukan BFS.
- [ ] Bisa jelaskan `parent` dan rekonstruksi rute.
- [ ] Bisa jelaskan anti-siklus di Prim (`inTree`).
- [ ] Bisa hitung ongkir 6 km → Rp24.000.
- [ ] Tahu MST = 9 sisi, total 32 km, Rp128.000.
- [ ] Tahu kasus invalid, unreachable, sumber=tujuan.
- [ ] Bisa jalankan program dan tunjukkan menu 2, 3, 4.

Selamat belajar. Pahami alurnya, hafal angka kunci, dan latih menjelaskan dengan kata sendiri.
