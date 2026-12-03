# Rancangan Program

## 1. Flowchart

[Flowchart](./image/image.png)

## 2. Rancangan Struct Data

Struktur Tugas merepresentasikan satu data tugas di dalam sistem beserta informasi tenggat, tingkat kesulitan, skor prioritas, dan status urgensi. Kumpulan data ini disimpan dalam array Tugas daftarTugas[MAX_TUGAS] dengan kapasitas maksimal MAX_TUGAS (25).

```c
#define MAX_TUGAS 25
#define MAX_TEKS 80
#define MAX_STATUS 16

typedef struct {
    char namaTugas[MAX_TEKS];
    char mataKuliah[MAX_TEKS];
    int sisaHari;
    int tingkatKesulitan; /* Skala 1 - 5 */
    int skorPrioritas;    /* Dihitung otomatis */
    char status[MAX_STATUS]; /* Kritis, Segera, Aman */
} Tugas;
```

## 3. Daftar Fungsi

| Fungsi | Tanggung jawab |
| --- | --- |
| buangSisaInput() | Membuang sisa karakter pada buffer input sampai karakter newline atau EOF agar pembacaan input berikutnya tidak terganggu |
| bacaBarisTeks(tujuan, ukuran) | Membaca satu baris teks secara aman, menghapus karakter newline di akhir jika ada, serta membersihkan sisa buffer bila input melebihi kapasitas |
| bacaIntAman(nilai) | Membaca input bilangan bulat aman, menolak karakter ekstra atau format tidak valid, serta mengembalikan status valid (1) atau tidak valid (0) |
| ubahKeHurufKecil(sumber, tujuan, ukuran) | Menyalin teks ke bentuk huruf kecil agar pencocokan kata kunci tidak peka huruf besar atau kecil |
| hitungSkorDanStatus(t) | Menghitung skorPrioritas berdasarkan bobot sisa hari dan tingkat kesulitan, lalu menetapkan status (Kritis, Segera, atau Aman) |
| muatDataContoh(daftar, kapasitas) | Memuat data contoh awal tugas ke array utama dengan memperhatikan batas kapasitas maksimum |
| tambahTugas(daftar, jumlah, kapasitas) | Meminta dan memvalidasi input tugas baru, menghitung skor serta status, lalu menyimpannya ke array jika kapasitas masih tersedia |
| cetakSatuTugas(nomor, t) | Mencetak rincian satu data tugas dalam format baris yang teratur |
| tampilkanSemuaTugas(daftar, jumlah) | Menampilkan seluruh tugas yang tersimpan atau menampilkan pesan bila belum ada data |
| urutkanPrioritasBubbleSort(daftar, jumlah) | Mengurutkan data tugas secara menurun berdasarkan skorPrioritas (dan sisaHari terkecil sebagai penentu urutan jika skor sama) menggunakan Bubble Sort |
| cariTugasLinearSearch(daftar, jumlah) | Mencari tugas berdasarkan kata kunci mata kuliah menggunakan Linear Search dan pencocokan substring |
| keteranganRataKesulitan(rata) | Menentukan keterangan tingkat beban kesulitan berdasarkan nilai rata-rata kesulitan |
| tampilkanStatistik(daftar, jumlah) | Menghitung dan menampilkan total tugas, jumlah tugas Kritis, rata-rata tingkat kesulitan, serta tugas paling mendesak |
| tampilkanMenu() | Menampilkan daftar pilihan menu |
| main() | Menjalankan inisialisasi data awal dan perulangan menu utama (do-while + switch) hingga pengguna memilih keluar |