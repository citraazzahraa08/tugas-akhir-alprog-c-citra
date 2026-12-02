# Usulan Masalah: Sistem Manajemen Prioritas Tugas & Tenggat Waktu Mahasiswa

## Konteks dan Pengguna 
Calon pengguna adalah mahasiswa yang mengambil beberapa mata kuliah sekaligus dengan tugas serta tenggat waktu yang berbeda.

## Masalah dan Cara Saat Ini
Catatan tugas sering kali tersebar tidak beraturan di catatan HP, chat grup kelas ataupun ingatan sehingga menimbulkan kendala ketika tenggat waktu berdekatan atau tingkat prioritasnya berbeda. Selama ini daftar tugas masih dicatat secara manual tanpa urutan prioritas maupun tenggat yang jelas dan terstruktur, sehingga pengguna harus memeriksa catatan satu per satu untuk melihat tugas mendesak atau mencari tugas mata kuliah tertentu.

## Bukti Konteks (Empathize)
Berdasarkan wawancara dengan rekan mahasiswa (dianonimkan), narasumber mengaku sering mencatat tugas di catatan HP, chat grup kelas, atau bahkan pernah tidak mencatatnya. Ketika memasuki minggu-minggu dimana tugas menumpuk, narasumber kesulitan menentukan mana yang harus dikerjakan lebih dulu karena tenggat dan kepentingannya tidak tersusun, serta sering membuka catatan berkali-kali satu per satu untuk mengecek progres tugas mata kuliah tertentu.

## Solusi
Program berbasis terminal menggunakan bahasa C yang menyimpan sekumpulan data tugas (nama tugas, mata kuliah, sisa hari menuju deadline, tingkat kesulitan skala 1–5, dan skor prioritas) ke dalam array of struct. Kemudian data diolah dengan menghitung skor prioritas, menetapkan status urgensi (Kritis, Segera, Aman), dan menampilkan rekap statistik (seperti jumlah tugas prioritas utama, rata-rata tingkat kesulitan, serta tugas paling mendesak). 

## Rencana Data
Data tugas disimpan dalam *array of struct* berkapasitas minimal 20 data yang dilengkapi data contoh awal saat program dimulai. Setiap elemen *struct* memuat nama tugas, nama mata kuliah, sisa hari menuju tenggat waktu, tingkat kesulitan (skala 1–5), dan skor prioritas.

## Sorting dan Searching
- **Sorting:** Mengurutkan daftar tugas dari skor prioritas tertinggi ke terendah menggunakan algoritma *Bubble Sort* agar tugas paling mendesak mudah terlihat di urutan atas.
- **Searching:** Mencari tugas berdasarkan nama mata kuliah menggunakan *Linear Search* untuk menampilkan tugas yang relevan dengan mata kuliah tertentu.

## Batasan
- Berbasis teks/CLI di terminal (tanpa antarmuka grafis/GUI atau aplikasi mobile).
- Tidak terhubung ke kalender eksternal, notifikasi otomatis sistem operasi, atau fitur kolaborasi multi-pengguna/akun daring.
- Fokus pada pengelolaan data tugas di memori/file lokal sederhana sesuai cakupan mata kuliah Algoritma dan Pemrograman.