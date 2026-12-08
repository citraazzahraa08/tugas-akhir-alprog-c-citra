# Sistem Manajemen Tugas & Tenggat Waktu Mahasiswa

**Tugas Akhir Mata Kuliah Algoritma Pemrograman**

- **Nama:** Citra Azzahra
- **Kelas:** MKB 1A
- **Program Studi:** Mekatronika dan Kecerdasan Buatan

## Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan

Aplikasi ini ditujukan bagi **mahasiswa yang mengambil beberapa mata kuliah sekaligus dengan beban tugas serta tenggat waktu yang berbeda-beda**, yang selama ini menghadapi masalah catatan tugas tersebar tidak teratur di catatan HP, chat grup kelas, maupun ingatan serta dicatat secara manual tanpa urutan prioritas atau tenggat yang jelas sehingga menyulitkan saat tenggat berdekatan dan memaksa pengguna memeriksa catatan satu per satu untuk melihat tugas mendesak atau mencari tugas mata kuliah tertentu. Sebagai **solusinya** dengan dibuatnya program berbasis teks di terminal menggunakan bahasa C yang menyimpan data tugas (nama tugas, mata kuliah, sisa hari menuju tenggat waktu, tingkat kesulitan skala 1–5, skor prioritas, dan status urgensi Kritis/Segera/Aman) ke dalam *array of struct* berkapasitas maksimal 25 data, lalu mengolahnya untuk menghitung skor dan status prioritas, menampilkan daftar tugas, mengurutkan prioritas dengan *Bubble Sort*, mencari tugas berdasarkan mata kuliah dengan *Linear Search*, serta menampilkan rekap statistik (total tugas, jumlah tugas prioritas utama, rata-rata tingkat kesulitan beserta keterangannya, dan tugas paling mendesak). Program ini memiliki **batasan** berupa antarmuka berbasis teks di terminal tanpa GUI atau aplikasi *mobile*, tidak terhubung ke kalender eksternal, notifikasi otomatis sistem operasi, maupun fitur kolaborasi multi-pengguna/akun daring, serta memfokuskan pengelolaan data di memori selama program berjalan sesuai cakupan mata kuliah Algoritma dan Pemrograman.

## Daftar Fitur dan Pemetaan Konsep

### 1. Daftar Fitur

1. **Tambah Tugas Baru:** Menambahkan data tugas baru (maksimal 25 item) lengkap dengan nama tugas, nama mata kuliah, sisa hari menuju tenggat waktu ($\ge 0$), serta tingkat kesulitan (skala `1–5`), disertai validasi input dan perhitungan skor prioritas serta status urgensi otomatis.
2. **Tampilkan Semua Tugas:** Menampilkan seluruh daftar tugas tersimpan satu per satu beserta rincian nama tugas, mata kuliah, sisa hari, tingkat kesulitan, skor prioritas, dan status urgensi, atau menampilkan pesan jika belum ada data.
3. **Pengurutan Berdasarkan Prioritas (*Bubble Sort*):** Mengurutkan seluruh daftar tugas secara menurun berdasarkan `skorPrioritas` (dan mendahulukan `sisaHari` lebih kecil bila skor sama) agar tugas paling mendesak berada di urutan teratas.
4. **Pencarian Tugas Berdasarkan Mata Kuliah (*Linear Search*):** Menelusuri baris data secara berurutan berdasarkan nama mata kuliah dengan menampilkan tugas yang sesuai beserta skor dan statusnya.
5. **Tampilkan Rekap Statistik:** Menghitung dan menampilkan total tugas tersimpan, jumlah tugas prioritas utama, rata-rata tingkat kesulitan beserta keterangannya, daftar tugas prioritas utama, serta tugas paling mendesak.

### 2. Pemetaan Konsep

#### Struktur Folder Repositori

```
├── docs/
│   ├── image/
│   │   └── image.png
│   ├── catatan-proses.md
│   ├── laporan.md
│   ├── penggunaan-ai.md
│   ├── pengujian.md
│   ├── rancangan.md
│   └── usulan-masalah.md
├── src/
│   ├── main.c
└── README.md
```

#### Pemetaan Lokasi 
Seluruh kode program berada pada berkas `src/main.c` dengan pembagian blok/fungsi sebagai berikut:

| Konsep | Komponen / Fungsi | Lokasi di `src/main.c` | Keterangan |
| :--- | :--- | :--- | :--- |
| ***Array of Struct*** | `typedef struct { ... } Tugas;` dan `Tugas daftarTugas[MAX_TUGAS];` | Baris 10–17 (`struct`), Baris 38–39 (`array` di `main()`), Baris 116–134 (`muatDataContoh()`), Baris 136–182 (`tambahTugas()`) | Menyimpan data tugas (nama tugas, mata kuliah, sisa hari, kesulitan skala `1–5`, skor prioritas, dan status) hingga maksimal `MAX_TUGAS` (`25`) dan memuat `5` data contoh awal. |
| **Fungsi** | `main()`, `tampilkanMenu()`, `buangSisaInput()`, `bacaBarisTeks()`, `bacaIntAman()`, `hitungSkorDanStatus()`, `cetakSatuTugas()`, `tampilkanSemuaTugas()`, `keteranganRataKesulitan()`, `tampilkanStatistik()` | Baris 20–35 (*prototypes*), Baris 37–76 (`main()`), Baris 78–114 & 184–200 (input & tampilan tugas), Baris 248–317 (statistik & menu) | Memisahkan alur menu utama, pembersihan *buffer* (`\n`/`EOF`), validasi input aman, perhitungan skor/status, pencetakan baris tugas, serta rekap statistik. |
| ***Sorting*** | `urutkanPrioritasBubbleSort()` | Baris 202–227 | Mengurutkan array `daftarTugas` secara menurun berdasarkan `skorPrioritas` (*tie-breaker* `sisaHari` lebih kecil) menggunakan *Bubble Sort* dengan flag `adaPertukaran`. |
| ***Searching*** | `ubahKeHurufKecil()` dan `cariTugasLinearSearch()` | Baris 116–123 (`ubahKeHurufKecil()`), Baris 229–256 (`cariTugasLinearSearch()`) | Menormalkan kata kunci dan `mataKuliah` ke huruf kecil lalu menelusuri array secara berurutan (*Linear Search*) dengan pencocokan *substring* `strstr()`. |

## Compiler/Lingkungan Pengujian, Perintah Kompilasi, Cara Menjalankan, dan Contoh Penggunaan

### Compiler / Lingkungan Pengujian
Program dikembangkan dan diuji pada lingkungan terminal berbasis bahasa C (menggunakan *compiler* GCC / MinGW, misalnya di Visual Studio Code).

### Perintah Kompilasi dan Cara Menjalankan
1. Buka terminal dan arahkan ke direktori utama repositori (`tugas-akhir-alprog-c`).
2. Kompilasi kode sumber menggunakan *compiler* GCC:

   ```bash
   gcc -Wall -Wextra src/main.c -o main
   ```
### Cara Menjalankan dan Contoh Penggunaan 

#### Cara Menjalankan

1. **Jalankan program hasil kompilasi:**
- Windows (Command Prompt / PowerShell):
```
.\main.exe
```
- Linux / macOS: 
```
./main
```
2. **Setelah program berjalan, lima data tugas contoh akan dimuat secara otomatis dan menu utama (1–5 serta 0 untuk keluar) akan ditampilkan di terminal.**

#### Contoh Penggunaan

```
=== SISTEM MANAJEMEN PRIORITAS TUGAS ===
1. Tambah tugas
2. Tampilkan semua tugas
3. Urutkan berdasarkan prioritas
4. Cari tugas berdasarkan mata kuliah
5. Tampilkan rekap statistik
0. Keluar
Pilih menu: 1

=== TAMBAH TUGAS BARU ===
Nama tugas        : kuiz mattek
Nama mata kuliah  : matematika teknik
Sisa hari (>= 0)  : 2
Kesulitan (1 - 5) : 4

Tugas berhasil ditambahkan! [Skor: 75 | Status: Kritis]

=== SISTEM MANAJEMEN PRIORITAS TUGAS ===
1. Tambah tugas
2. Tampilkan semua tugas
3. Urutkan berdasarkan prioritas
4. Cari tugas berdasarkan mata kuliah
5. Tampilkan rekap statistik
0. Keluar
Pilih menu: 4

Masukkan nama/kata kunci mata kuliah: BASIS DATA

=== HASIL PENCARIAN MATA KULIAH: "BASIS DATA" ===
 1. Ringkasan Bab Normalisasi    | Basis Data            | Sisa:  6 hr | Sulit: 2/5 | Skor:  40 | Status: Aman
```

## Link Vidio 
link youtube: https://youtu.be/YELJbZa-_Q4?feature=shared
