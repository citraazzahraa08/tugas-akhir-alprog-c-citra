# Catatan Proses

## 1. Kode Non Final

```c
#include <stdio.h>
#include <string.h>

#define MAX_TUGAS 25
#define MAX_TEKS 80
#define MAX_STATUS 16

typedef struct {
    char namaTugas[MAX_TEKS];
    char mataKuliah[MAX_TEKS];
    int sisaHari;
    int tingkatKesulitan;
    int skorPrioritas;
    char status[MAX_STATUS];
} Tugas;

void buangSisaInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void hitungSkorDanStatus(Tugas *tugas) {
    int bobotHari;

    if (tugas->sisaHari <= 1) {
        bobotHari = 50;
    } else if (tugas->sisaHari <= 3) {
        bobotHari = 35;
    } else if (tugas->sisaHari <= 7) {
        bobotHari = 20;
    } else {
        bobotHari = 10;
    }

    tugas->skorPrioritas = bobotHari + (tugas->tingkatKesulitan * 10);

    if (tugas->skorPrioritas >= 75 || tugas->sisaHari <= 1) {
        strcpy(tugas->status, "Kritis");
    } else if (tugas->skorPrioritas >= 50 || tugas->sisaHari <= 3) {
        strcpy(tugas->status, "Segera");
    } else {
        strcpy(tugas->status, "Aman");
    }
}

int muatDataContoh(Tugas daftarTugas[], int kapasitas) {
    int jumlahAwal = 0;
    if (kapasitas >= 5) {
        strcpy(daftarTugas[0].namaTugas, "Laporan Praktikum Jaringan");
        strcpy(daftarTugas[0].mataKuliah, "Jaringan Komputer");
        daftarTugas[0].sisaHari = 1;
        daftarTugas[0].tingkatKesulitan = 4;
        hitungSkorDanStatus(&daftarTugas[0]);

        strcpy(daftarTugas[1].namaTugas, "Ringkasan Bab Normalisasi");
        strcpy(daftarTugas[1].mataKuliah, "Basis Data");
        daftarTugas[1].sisaHari = 6;
        daftarTugas[1].tingkatKesulitan = 2;
        hitungSkorDanStatus(&daftarTugas[1]);

        strcpy(daftarTugas[2].namaTugas, "Latihan Pointer dan Struct");
        strcpy(daftarTugas[2].mataKuliah, "Algoritma Pemrograman");
        daftarTugas[2].sisaHari = 3;
        daftarTugas[2].tingkatKesulitan = 4;
        hitungSkorDanStatus(&daftarTugas[2]);

        strcpy(daftarTugas[3].namaTugas, "Review Jurnal Metodologi");
        strcpy(daftarTugas[3].mataKuliah, "Metodologi Penelitian");
        daftarTugas[3].sisaHari = 9;
        daftarTugas[3].tingkatKesulitan = 3;
        hitungSkorDanStatus(&daftarTugas[3]);

        strcpy(daftarTugas[4].namaTugas, "Tugas Pendahuluan Modul 4");
        strcpy(daftarTugas[4].mataKuliah, "Sistem Operasi");
        daftarTugas[4].sisaHari = 2;
        daftarTugas[4].tingkatKesulitan = 5;
        hitungSkorDanStatus(&daftarTugas[4]);

        jumlahAwal = 5;
    }
    return jumlahAwal;
}

void tampilkanSemuaTugas(const Tugas daftarTugas[], int jumlahTugas) {
    int i;
    if (jumlahTugas == 0) {
        printf("Belum ada data tugas.\n");
        return;
    }

    printf("\n--- Daftar Tugas ---\n");
    for (i = 0; i < jumlahTugas; i++) {
        printf("%d. %s | MK: %s | Sisa: %d hari | Sulit: %d | Skor: %d | Status: %s\n",
               i + 1,
               daftarTugas[i].namaTugas,
               daftarTugas[i].mataKuliah,
               daftarTugas[i].sisaHari,
               daftarTugas[i].tingkatKesulitan,
               daftarTugas[i].skorPrioritas,
               daftarTugas[i].status);
    }
}

void tambahTugas(Tugas daftarTugas[], int *jumlahTugas, int kapasitas) {
    Tugas tugasBaru;

    if (*jumlahTugas >= kapasitas) {
        printf("Kapasitas tugas penuh.\n");
        return;
    }

    printf("Nama tugas: ");
    fgets(tugasBaru.namaTugas, MAX_TEKS, stdin);
    tugasBaru.namaTugas[strcspn(tugasBaru.namaTugas, "\n")] = '\0';

    printf("Mata kuliah: ");
    fgets(tugasBaru.mataKuliah, MAX_TEKS, stdin);
    tugasBaru.mataKuliah[strcspn(tugasBaru.mataKuliah, "\n")] = '\0';

    printf("Sisa hari: ");
    scanf("%d", &tugasBaru.sisaHari);

    printf("Tingkat kesulitan (1-5): ");
    scanf("%d", &tugasBaru.tingkatKesulitan);
    buangSisaInput();

    hitungSkorDanStatus(&tugasBaru);
    daftarTugas[*jumlahTugas] = tugasBaru;
    (*jumlahTugas)++;
    printf("Tugas berhasil ditambahkan.\n");
}

void urutkanPrioritasBubbleSort(Tugas daftarTugas[], int jumlahTugas) {
    int i, j;
    Tugas temp;

    for (i = 0; i < jumlahTugas - 1; i++) {
        for (j = 0; j < jumlahTugas - 1 - i; j++) {
            if (daftarTugas[j].skorPrioritas < daftarTugas[j + 1].skorPrioritas ||
                (daftarTugas[j].skorPrioritas == daftarTugas[j + 1].skorPrioritas &&
                 daftarTugas[j].sisaHari > daftarTugas[j + 1].sisaHari)) {
                temp = daftarTugas[j];
                daftarTugas[j] = daftarTugas[j + 1];
                daftarTugas[j + 1] = temp;
            }
        }
    }
    printf("Urutan prioritas berhasil diperbarui.\n");
}

void cariTugasLinearSearch(const Tugas daftarTugas[], int jumlahTugas) {
    char kataKunci[MAX_TEKS];
    int i, ditemukan = 0;

    printf("Mata kuliah: ");
    fgets(kataKunci, MAX_TEKS, stdin);
    kataKunci[strcspn(kataKunci, "\n")] = '\0';

    /* Kendala versi non-final: strstr() langsung bersifat peka huruf besar/kecil */
    for (i = 0; i < jumlahTugas; i++) {
        if (strstr(daftarTugas[i].mataKuliah, kataKunci) != NULL) {
            printf("- %s (%s) | Skor: %d | Status: %s\n",
                   daftarTugas[i].namaTugas,
                   daftarTugas[i].mataKuliah,
                   daftarTugas[i].skorPrioritas,
                   daftarTugas[i].status);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("Data tidak ditemukan.\n");
    }
}

void tampilkanStatistik(const Tugas daftarTugas[], int jumlahTugas) {
    int i;
    int jumlahKritis = 0;
    int totalKesulitan = 0;

    if (jumlahTugas == 0) {
        printf("Belum ada data tugas untuk dihitung statistiknya.\n");
        return;
    }

    for (i = 0; i < jumlahTugas; i++) {
        if (strcmp(daftarTugas[i].status, "Kritis") == 0) {
            jumlahKritis++;
        }
        totalKesulitan += daftarTugas[i].tingkatKesulitan;
    }

    printf("\n--- Rekap Statistik ---\n");
    printf("Total tugas: %d\n", jumlahTugas);
    printf("Tugas Kritis: %d\n", jumlahKritis);
    printf("Rata-rata kesulitan: %.2f\n", (double)totalKesulitan / jumlahTugas);
}

int main(void) {
    Tugas daftarTugas[MAX_TUGAS];
    int jumlahTugas = muatDataContoh(daftarTugas, MAX_TUGAS);
    int pilihan;

    do {
        printf("\n=== SISTEM MANAJEMEN PRIORITAS TUGAS ===\n");
        printf("1. Tambah tugas\n");
        printf("2. Tampilkan semua tugas\n");
        printf("3. Urutkan prioritas\n");
        printf("4. Cari mata kuliah\n");
        printf("5. Tampilkan rekap statistik\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {
            printf("Input harus angka.\n");
            buangSisaInput();
            pilihan = -1;
            continue;
        }
        buangSisaInput();

        switch (pilihan) {
            case 1:
                tambahTugas(daftarTugas, &jumlahTugas, MAX_TUGAS);
                break;
            case 2:
                tampilkanSemuaTugas(daftarTugas, jumlahTugas);
                break;
            case 3:
                urutkanPrioritasBubbleSort(daftarTugas, jumlahTugas);
                break;
            case 4:
                cariTugasLinearSearch(daftarTugas, jumlahTugas);
                break;
            case 5:
                tampilkanStatistik(daftarTugas, jumlahTugas);
                break;
            case 0:
                printf("Keluar dari program.\n");
                break;
            default:
                printf("Pilihan tidak tersedia.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}
```

## 2. Satu Kendala yang Dialami 
kendala yang dialami yaitu masih terdapat sisa karakter newline di buffer input dan ketika ingin mencari tugas di suatu data mata kuliah yang telah di input misalnya data tersimpan sebagai "Basis Data" lalu pengguna mengetik "basis" atau "BASIS", kecocokannya bisa gagal karena perbedaan kapitalisasi.

## 3. Upaya Perbaikan
Untuk upaya perbaikan yang saya lakukan adalah menambahkan fungsi baru pembersih sisa buffer dan menambahkan fungsi `ubahKeHurufKecil()` untuk mengubah salinan teks nama mata kuliah yang diketik pengguna menjadi huruf kecil semua. Setelah keduanya sama-sama berbentuk huruf kecil, barulah keduanya dicek menggunakan `strstr()`. Dengan cara ini, pengguna bebas mengetik pakai huruf besar, huruf kecil, atau campuran tanpa takut salah pencocokan.