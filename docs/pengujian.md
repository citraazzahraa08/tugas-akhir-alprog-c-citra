# Pengujian

## 1. Tabel Kasus Uji

| No. | Skenario / Input | Hasil Diharapkan | Hasil Aktual | Status | Catatan |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 1 | *Alur normal dengan masukan valid:* Pilih menu 1, isi contoh: nama tugas kuiz mattek, mata kuliah matematika teknik, sisa hari 2, kesulitan 4. | Tugas tersimpan dan menampilkan skor prioritas serta status yang dihitung otomatis. | Menampilkan Tugas berhasil ditambahkan! [Skor: 75 \| Status: Kritis]. | Berhasil | Bobot sisa hari 2 (35) + kesulitan 4 * 10 (40) = 75 (Kritis). |
| 2 | *Kondisi belum ada data:* Atur jumlahTugas = 0, lalu pilih menu 2 (Tampilkan semua tugas). | Program tidak error dan menampilkan pesan bahwa belum ada data tugas. | Menampilkan Belum ada data tugas tersimpan.. | Berhasil | - |
| 3 | *Pencarian dengan data ditemukan:* Pilih menu 4, lalu masukkan Mata kuliah yang ingin dicari, contoh: basis data. | Menampilkan tugas yang cocok dengan mata kuliah Basis Data. | Menampilkan Ringkasan Bab Normalisasi \| Basis Data \| Sisa: 6 hr \| Sulit: 2/5 \| Skor: 40 \| Status: Aman. | Berhasil | Pencarian berjalan normal dan tidak peka huruf besar/kecil. |
| 4 | *Pencarian dengan data tidak ditemukan:* Pilih menu 4, lalu masukkan kata kunci, contoh: kimia. | Menampilkan pesan bahwa tugas untuk mata kuliah tersebut tidak ditemukan. | Menampilkan Tidak ditemukan tugas untuk mata kuliah "kimia".. | Berhasil | - |
| 5 | *Pengurutan dari awal yang belum teratur:* Pilih menu 3 saat daftar tugas belum terurut. | Daftar tugas terurut menurun berdasarkan skorPrioritas (dan sisaHari lebih kecil bila skor sama). | Menampilkan urutan skor 90, 85, 75, lalu dua tugas berskor 40 dengan sisa 6 hr sebelum 9 hr. | Berhasil | Bubble Sort berjalan sesuai dengan rencana. |
| 6 | *Validasi pilihan menu di luar rentang:* Pilih menu 6 pada menu utama. | Program menolak pilihan di luar rentang 0 - 5 dan menampilkan pesan peringatan yang jelas. | Menampilkan Pilihan menu tidak tersedia. Silakan pilih angka 0 - 5.. | Berhasil | Program kembali ke menu utama tanpa error. |