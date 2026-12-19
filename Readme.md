# Analisis Kompleksitas Algoritma: Perbandingan Iteratif vs Rekursif pada Perhitungan Fibonacci Retracement Pasar Saham

Repositori ini berisi implementasi Tugas Besar mata kuliah **Analisis Kompleksitas Algoritma**. Aplikasi membandingkan efisiensi waktu eksekusi (*running time*) dan penggunaan memori antara pendekatan **Iteratif** dan **Rekursif** dalam menghitung level **Fibonacci Retracement** menggunakan data harga historis saham.

---

## Anggota Kelompok

| No | Nama Lengkap | NIM | 
| 1 | **Hably Arkan Hady** | **109082500204** | 
| 2 | **Antonny Dzaka Fadhillah** | **109082500038**  |
| 3 | **Filanda Yusran Tri Ahnaf** | **109082500144** | 

---

# Cara Menjalankan
1. Nyalakan server dengan `program.exe`
2. buka ` https://antonnydzaka.github.io/Tubes-AKA/`

## Deskripsi Studi Kasus & Analisis Kompleksitas

Dalam analisis teknikal pasar modal, **Fibonacci Retracement** digunakan untuk memprediksi level *support* dan *resistance* potensial dengan membagi rentang antara harga puncak tertinggi (*Swing High*) dan harga lembah terendah (*Swing Low*) berdasarkan rasio deret Fibonacci (`23.6%`, `38.2%`, `50.0%`, `61.8%` / *Golden Ratio*, dan `78.6%`).

Program memproses $n$ hari data perdagangan historis saham (`High`, `Low`, `Close`) menggunakan dua paradigma algoritma yang berbeda:

| Aspek Analisis | Pendekatan Iteratif (`iteratif.cpp`) | Pendekatan Rekursif (`rekursif.cpp`) |
| :--- | :--- | :--- |
| **Mekanisme Kerja** | Memindai array data harga saham sepanjang $n$ elemen menggunakan satu perulangan `for` untuk mencari `maxHigh` dan `minLow`. | Memindai array data harga saham dengan memanggil fungsi `cariMinMaxRekursif(idx + 1, n)` secara berulang hingga mencapai *base case* (`idx >= n`). |
| **Kompleksitas Waktu** | $\Theta(n) \subset O(n)$ (Linear) | $\Theta(n) \subset O(n)$ (Linear) |
| **Kompleksitas Ruang** | $O(1)$ (Konstan) | $O(n)$ (Linear terhadap kedalaman *call stack*) |
| **Karakteristik Empiris** | Eksekusi lebih cepat karena tidak memerlukan alokasi *stack frame* baru pada setiap iterasi. | Memiliki *function call overhead* pada setiap pemanggilan fungsi sehingga waktu eksekusi empiris lebih tinggi dibanding versi iteratif. |

---

## Fitur Utama Aplikasi

1. **Antarmuka Web Interaktif (`index.html`):** Visualisasi modern yang terhubung langsung dengan server HTTP lokal berbasis **C++17**.
2. **Pemilihan Metode Algoritma:** Pengguna dapat menjalankan mode **Iteratif**, **Rekursif**, atau **Bandingkan Keduanya** secara bersamaan.
3. **Kontrol Ukuran Input ($n$):** Mendukung pengujian ukuran masukan bebas ($n = 1$ hingga $n = 10.000$ hari) maupun pengujian otomatis multi-ukuran (*Benchmark Multi-n*).
4. **Tabel Perbandingan *Running Time*:** Menampilkan level harga Fibonacci Retracement beserta catatan waktu eksekusi rata-rata dalam satuan mikrodetik ($\mu s$).
5. **Visualisasi Grafik *Real-Time*:** Menampilkan grafik pergerakan harga saham beserta garis level Fibonacci Retracement dan kurva pertumbuhan *running time* menggunakan **Chart.js** (dilengkapi fitur ekspor grafik ke format PNG).

---

## Struktur Folder Repositori

```text
Tubes-AKA/
├── main.cpp                # Server HTTP lokal C++17 (port 7860) & pembaca dataset CSV
├── models.h                # Definisi struktur data StockData & FibResult
├── index.html              # Antarmuka web interaktif & visualisasi grafik Chart.js
├── algoritma/
│   ├── iteratif.h          # Header fungsi algoritma iteratif
│   ├── iteratif.cpp        # Implementasi perhitungan Fibonacci Retracement iteratif
│   ├── rekursif.h          # Header fungsi algoritma rekursif
│   └── rekursif.cpp        # Implementasi perhitungan Fibonacci Retracement rekursif
├── dataset/                # Folder file CSV harga historis saham (Kaggle / Yahoo Finance)
└── README.md               # Dokumentasi proyek & panduan kompilasi