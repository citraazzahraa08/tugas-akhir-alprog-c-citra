# Laporan — Sistem Manajemen Prioritas Tugas & Tenggat Waktu Mahasiswa

## 1. Analisis Masalah, Bukti Empathize, Solusi, dan Batasan

### Analisis Masalah
Catatan tugas sering kali tersebar tidak beraturan di catatan HP, chat grup kelas, maupun ingatan, sehingga menimbulkan kendala saat tenggat waktu berdekatan atau tingkat prioritasnya berbeda. Selama ini daftar tugas masih dicatat secara manual tanpa urutan prioritas maupun tenggat yang jelas dan terstruktur, sehingga pengguna harus memeriksa catatan satu per satu untuk melihat tugas mendesak atau mencari tugas mata kuliah tertentu.

### Bukti Empathize
Berdasarkan wawancara dengan rekan mahasiswa (dianonimkan), narasumber mengaku sering mencatat tugas di catatan HP, chat grup kelas, atau bahkan pernah tidak mencatatnya. Ketika memasuki minggu-minggu saat tugas menumpuk, narasumber kesulitan menentukan mana yang harus dikerjakan lebih dulu karena tenggat dan kepentingannya tidak tersusun, serta sering membuka catatan berkali-kali satu per satu untuk mengecek progres tugas mata kuliah tertentu.

### Solusi
Program berbasis terminal menggunakan bahasa C yang menyimpan sekumpulan data tugas (nama tugas, mata kuliah, sisa hari menuju deadline, tingkat kesulitan skala 1–5, dan skor prioritas) ke dalam array of struct. Kemudian data diolah dengan menghitung skor prioritas, menetapkan status urgensi (Kritis, Segera, Aman), dan menampilkan rekap statistik (seperti jumlah tugas prioritas utama, rata-rata tingkat kesulitan, serta tugas paling mendesak). 


### Batasan
* Berbasis teks di terminal (tanpa antarmuka grafis/GUI atau aplikasi mobile)
* Menggunakan Algoritma Sorting (Bubble Sort) dan Searching (Linear Search)

---

## 2. Algoritma, Rancangan Data dan Pembagian Fungsi

### Algoritma
Program dimulai dengan memuat lima data tugas contoh, lalu menghitung skor prioritas serta status tiap tugas sebelum masuk ke perulangan menu utama. Di dalam menu utama, pengguna diminta memasukkan pilihan menu; apabila input bukan berupa angka, program menampilkan pesan *"input tidak valid"* lalu kembali ke menu, sedangkan jika berupa angka program akan memprosesnya sesuai pilihan yang dipilih

Jika memilih menu 1 (Tambah Tugas), program memeriksa apakah kapasitas 25 tugas sudah penuh; jika penuh, program menampilkan pesan kapasitas penuh lalu kembali ke menu, sementara jika belum penuh program meminta input nama tugas dan nama mata kuliah yang diulang bila kosong, lalu meminta sisa hari dan tingkat kesulitan (1–5) yang diulang bila tidak valid (sisa hari < 0 atau kesulitan di luar 1–5). Setelah data valid, program menghitung skor prioritas dan status (Kritis / Segera / Aman), menyimpan tugas ke daftar dengan menambah jumlah tugas sebanyak satu, menampilkan rincian tugas, lalu kembali ke menu utama.

Jika memilih menu 2 (Tampilkan Semua Tugas), program memeriksa ketersediaan data dan menampilkan *"belum ada data tugas"* bila kosong, atau menampilkan seluruh tugas satu per satu beserta nama tugas, mata kuliah, sisa hari, tingkat kesulitan, skor, dan status bila ada, lalu kembali ke menu.

Jika memilih menu 3 (Urutkan Berdasarkan Prioritas), program mengecek apakah ada data dan menampilkan *"belum ada data untuk diurutkan"* bila kosong, atau mengurutkan tugas dari skor tertinggi ke terendah (dengan sisa hari lebih sedikit didahulukan bila skor sama) menggunakan Bubble Sort, menampilkan hasil urutan, lalu kembali ke menu.

Jika memilih menu 4 (Cari Tugas Berdasarkan Mata Kuliah), program memeriksa ketersediaan data dan menampilkan *"belum ada data untuk dicari"* bila kosong, sedangkan bila ada data program meminta input mata kuliah yang diulang jika kosong. Kata kunci tersebut lalu dicocokkan ke mata kuliah tiap tugas dengan mengabaikan huruf besar atau kecil; bila ada yang cocok program menampilkan semua tugas yang sesuai lalu kembali ke menu, dan bila tidak ada program menampilkan *"tugas tidak ditemukan"* sebelum kembali ke menu.

Jika memilih menu 5 (Rekap Statistik), program memeriksa ketersediaan data dan menampilkan "belum ada data untuk dihitung" bila kosong, sedangkan bila ada data program menghitung jumlah tugas prioritas utama, total tugas tersimpan, rata-rata kesulitan, serta tugas paling mendesak. Program kemudian menampilkan total tugas, jumlah tugas prioritas utama, dan rata-rata kesulitan beserta keterangannya (Ringan / Sedang / Berat), dilanjutkan pemeriksaan tugas prioritas utama untuk menampilkan daftarnya atau pesan "tidak ada tugas prioritas utama", lalu menampilkan tugas paling mendesak dan kembali ke menu.

Terakhir, memilih menu 0 akan menampilkan "keluar dari program" lalu mengakhiri eksekusi (Selesai), sedangkan pilihan di luar menu yang tersedia akan menampilkan "pilihan menu tidak tersedia" dan kembali ke menu utama.

### Rancangan Data
Struktur Tugas merepresentasikan satu entitas tugas beserta atribut tenggat, tingkat kesulitan, skor prioritas, dan status urgensi, yang dikumpulkan dalam array Tugas daftarTugas[MAX_TUGAS]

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

### Pembagian Fungsi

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

---

### 3. Pemilihan Algoritma Sorting dan Searching

- *Sorting: Bubble Sort* (urutkanPrioritasBubbleSort): Dipilih untuk mengurutkan daftar tugas dari skor prioritas tertinggi ke terendah (dengan aturan sisaHari lebih kecil didahulukan bila skor sama) agar tugas paling mendesak mudah terlihat di urutan atas. 
- *Searching: Linear Search* (cariTugasLinearSearch): Dipilih untuk mencari tugas berdasarkan nama mata kuliah dengan pencocokan substring (strstr) pada salinan string yang sudah dinormalisasi ke huruf kecil (ubahKeHurufKecil). Linear Search cocok karena data tugas tidak selalu terurut berdasarkan abjad nama mata kuliah, memungkinkan pencocokan sebagian kata kunci (misalnya "basis" atau "BASIS DATA" pada "Basis Data"), serta dapat menampilkan seluruh tugas yang cocok pada mata kuliah yang sama

---

### 4. Batasan

* Tidak terhubung ke kalender eksternal, notifikasi otomatis sistem operasi, atau fitur kolaborasi multi-pengguna/akun daring.
* Fokus pada pengelolaan data tugas di memori selama program berjalan sesuai cakupan mata kuliah Algoritma dan Pemrograman.