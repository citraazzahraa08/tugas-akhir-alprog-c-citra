#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TUGAS 25
#define MAX_TEKS 80
#define MAX_STATUS 16

/* definisi tipe data struct */
typedef struct {
    char namaTugas[MAX_TEKS]; 
    char mataKuliah[MAX_TEKS];
    int sisaHari;
    int tingkatKesulitan; /* Skala 1 - 5 */
    int skorPrioritas;    /* Dihitung otomatis */
    char status[MAX_STATUS]; /* Kritis, Segera, Aman */
} Tugas;

/* Deklarasi fungsi pembantu & fitur utama (function prototypes) */
void buangSisaInput(void); /* void di dalam kurung artinya tidak menerima parameter/argumen apapun */
void bacaBarisTeks(char *tujuan, int ukuran);
int bacaIntAman(int *nilai);
void ubahKeHurufKecil(const char *sumber, char *tujuan, int ukuran);
void hitungSkorDanStatus(Tugas *t);
int muatDataContoh(Tugas daftar[], int kapasitas);
void tambahTugas(Tugas daftar[], int *jumlah, int kapasitas);
void cetakSatuTugas(int nomor, const Tugas *t);
void tampilkanSemuaTugas(const Tugas daftar[], int jumlah);
void urutkanPrioritasBubbleSort(Tugas daftar[], int jumlah);
void cariTugasLinearSearch(const Tugas daftar[], int jumlah);
const char *keteranganRataKesulitan(double rata);
void tampilkanStatistik(const Tugas daftar[], int jumlah);
void tampilkanMenu(void);

int main(void) { /* Menu Utama */
    Tugas daftarTugas[MAX_TUGAS]; /* array */
    int jumlahTugas = muatDataContoh(daftarTugas, MAX_TUGAS);
    int pilihan;

    do {
        tampilkanMenu();
        if (!bacaIntAman(&pilihan)) {
            printf("\nInput tidak valid! Masukkan angka menu yang tersedia.\n");
            continue; /* Melompat langsung ke iterasi berikutnya dari loop do while tanpa masuk ke switch (pilihan) */
        }

        switch (pilihan) { 
            case 1:
                tambahTugas(daftarTugas, &jumlahTugas, MAX_TUGAS);
                break; /* Menghentikan eksekusi switch setelah case 1 selesai agar tidak jatuh ke case 2 */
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
                printf("\nKeluar dari program. Semoga tugas-tugasmu selesai tepat waktu!\n");
                break;
            default: /* Menangani nilai pilihan berupa bilangan bulat yang tidak ada di daftar menu (0 - 5) */
                printf("\nPilihan menu tidak tersedia. Silakan pilih angka 0 - 5.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}

void buangSisaInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Membaca satu karakter dari stdin ke ch, lalu mengulang selama karakter itu bukan Enter ('\n') dan bukan akhir input/stream (EOF) */
    }
}

void bacaBarisTeks(char *tujuan, int ukuran) { 
    if (fgets(tujuan, ukuran, stdin) != NULL) {
        size_t len = strlen(tujuan);
        if (len > 0 && tujuan[len - 1] == '\n') {
            tujuan[len - 1] = '\0';
        } else {
            buangSisaInput();
        }
    } else {
        tujuan[0] = '\0';
        buangSisaInput();
    }
}

int bacaIntAman(int *nilai) {
    char baris[64];
    char ekstra;

    if (fgets(baris, sizeof(baris), stdin) == NULL) {
        return 0;
    }

    if (strchr(baris, '\n') == NULL) {
        buangSisaInput();
    }

    if (sscanf(baris, " %d %c", nilai, &ekstra) != 1) {
        return 0;
    }

    return 1;
}

void ubahKeHurufKecil(const char *sumber, char *tujuan, int ukuran) {
    int i = 0;
    while (sumber[i] != '\0' && i < ukuran - 1) {
        tujuan[i] = (char)tolower((unsigned char)sumber[i]);
        i++;
    }
    tujuan[i] = '\0';
}

void hitungSkorDanStatus(Tugas *t) {
    int bobotHari;

    if (t->sisaHari <= 1) {
        bobotHari = 50;
    } else if (t->sisaHari <= 3) {
        bobotHari = 35;
    } else if (t->sisaHari <= 7) {
        bobotHari = 20;
    } else {
        bobotHari = 10;
    }

    t->skorPrioritas = bobotHari + (t->tingkatKesulitan * 10);

    if (t->skorPrioritas >= 75 || t->sisaHari <= 1) {
        snprintf(t->status, sizeof(t->status), "Kritis");
    } else if (t->skorPrioritas >= 50 || t->sisaHari <= 3) {
        snprintf(t->status, sizeof(t->status), "Segera");
    } else {
        snprintf(t->status, sizeof(t->status), "Aman");
    }
}

int muatDataContoh(Tugas daftar[], int kapasitas) {
    Tugas awal[5] = {
        {"Laporan Praktikum Jaringan", "Jaringan Komputer", 1, 4, 0, ""},
        {"Latihan Pointer dan Struct", "Algoritma Pemrograman", 3, 4, 0, ""},
        {"Ringkasan Bab Normalisasi", "Basis Data", 6, 2, 0, ""},
        {"Tugas Pendahuluan Modul 4", "Sistem Operasi", 2, 5, 0, ""},
        {"Review Jurnal Metodologi", "Metode Penelitian", 9, 3, 0, ""}
    };

    int n = 5;
    if (n > kapasitas) {
        n = kapasitas;
    }

    for (int i = 0; i < n; i++) {
        daftar[i] = awal[i];
        hitungSkorDanStatus(&daftar[i]);
    }

    return n;
}

void tambahTugas(Tugas daftar[], int *jumlah, int kapasitas) {
    if (*jumlah >= kapasitas) {
        printf("\nKapasitas penyimpanan penuh (maksimal %d tugas). Tidak bisa menambah data baru.\n", kapasitas);
        return;
    }

    Tugas baru;

    printf("\n=== TAMBAH TUGAS BARU ===\n");
    do {
        printf("Nama tugas        : ");
        bacaBarisTeks(baru.namaTugas, sizeof(baru.namaTugas));
        if (strlen(baru.namaTugas) == 0) {
            printf("Nama tugas tidak boleh kosong.\n");
        }
    } while (strlen(baru.namaTugas) == 0);

    do {
        printf("Nama mata kuliah  : ");
        bacaBarisTeks(baru.mataKuliah, sizeof(baru.mataKuliah));
        if (strlen(baru.mataKuliah) == 0) {
            printf("Nama mata kuliah tidak boleh kosong.\n");
        }
    } while (strlen(baru.mataKuliah) == 0);

    while (1) {
        printf("Sisa hari (>= 0)  : ");
        if (!bacaIntAman(&baru.sisaHari) || baru.sisaHari < 0) {
            printf("Nilai tidak valid! Masukkan bilangan bulat >= 0.\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Kesulitan (1 - 5) : ");
        if (!bacaIntAman(&baru.tingkatKesulitan) ||
            baru.tingkatKesulitan < 1 || baru.tingkatKesulitan > 5) {
            printf("Nilai tidak valid! Masukkan angka kesulitan antara 1 sampai 5.\n");
        } else {
            break;
        }
    }

    hitungSkorDanStatus(&baru);
    daftar[*jumlah] = baru;
    (*jumlah)++;

    printf("\nTugas berhasil ditambahkan! [Skor: %d | Status: %s]\n",
           baru.skorPrioritas, baru.status);
}

void cetakSatuTugas(int nomor, const Tugas *t) {
    printf("%2d. %-28s | %-21s | Sisa: %2d hr | Sulit: %d/5 | Skor: %3d | Status: %s\n",
           nomor,
           t->namaTugas,
           t->mataKuliah,
           t->sisaHari,
           t->tingkatKesulitan,
           t->skorPrioritas,
           t->status);
}

void tampilkanSemuaTugas(const Tugas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nBelum ada data tugas tersimpan.\n");
        return;
    }

    printf("\n=== DAFTAR SEMUA TUGAS (%d data) ===\n", jumlah);
    for (int i = 0; i < jumlah; i++) {
        cetakSatuTugas(i + 1, &daftar[i]);
    }
}

void urutkanPrioritasBubbleSort(Tugas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nBelum ada data tugas untuk diurutkan.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        int adaPertukaran = 0;
        for (int j = 0; j < jumlah - 1 - i; j++) {
            /* Urutkan menurun berdasarkan skorPrioritas; jika sama, dahulukan sisaHari lebih kecil */
            if (daftar[j].skorPrioritas < daftar[j + 1].skorPrioritas ||
                (daftar[j].skorPrioritas == daftar[j + 1].skorPrioritas &&
                 daftar[j].sisaHari > daftar[j + 1].sisaHari)) {
                Tugas sementara = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = sementara;
                adaPertukaran = 1;
            }
        }
        if (!adaPertukaran) {
            break;
        }
    }

    printf("\nDaftar tugas berhasil diurutkan berdasarkan prioritas (tertinggi ke terendah):\n");
    for (int i = 0; i < jumlah; i++) {
        cetakSatuTugas(i + 1, &daftar[i]);
    }
}

void cariTugasLinearSearch(const Tugas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nBelum ada data tugas untuk dicari.\n");
        return;
    }

    char kataKunci[MAX_TEKS];
    char kunciKecil[MAX_TEKS];
    char mkKecil[MAX_TEKS];
    int ditemukan = 0;

    do {
        printf("\nMasukkan nama/kata kunci mata kuliah: ");
        bacaBarisTeks(kataKunci, sizeof(kataKunci));
        if (strlen(kataKunci) == 0) {
            printf("Kata kunci pencarian tidak boleh kosong.\n");
        }
    } while (strlen(kataKunci) == 0);

    ubahKeHurufKecil(kataKunci, kunciKecil, sizeof(kunciKecil));

    printf("\n=== HASIL PENCARIAN MATA KULIAH: \"%s\" ===\n", kataKunci);
    for (int i = 0; i < jumlah; i++) {
        ubahKeHurufKecil(daftar[i].mataKuliah, mkKecil, sizeof(mkKecil));
        if (strstr(mkKecil, kunciKecil) != NULL) {
            ditemukan++;
            cetakSatuTugas(ditemukan, &daftar[i]);
        }
    }

    if (ditemukan == 0) {
        printf("Tidak ditemukan tugas untuk mata kuliah \"%s\".\n", kataKunci);
    }
}

const char *keteranganRataKesulitan(double rata) {
    if (rata >= 3.67) {
        return "Berat - beban kesulitan seluruh tugas tergolong tinggi";
    } else if (rata >= 2.34) {
        return "Sedang - beban kesulitan seluruh tugas tergolong menengah";
    } else {
        return "Ringan - beban kesulitan seluruh tugas tergolong rendah";
    }
}

void tampilkanStatistik(const Tugas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nBelum ada data tugas untuk dihitung statistiknya.\n");
        return;
    }

    int jumlahPrioritasUtama = 0;
    int totalKesulitan = 0;
    int idxMendesak = 0;

    for (int i = 0; i < jumlah; i++) {
        if (strcmp(daftar[i].status, "Kritis") == 0) {
            jumlahPrioritasUtama++;
        }
        totalKesulitan += daftar[i].tingkatKesulitan;

        if (daftar[i].skorPrioritas > daftar[idxMendesak].skorPrioritas ||
            (daftar[i].skorPrioritas == daftar[idxMendesak].skorPrioritas &&
             daftar[i].sisaHari < daftar[idxMendesak].sisaHari)) {
            idxMendesak = i;
        }
    }

    double rataKesulitan = (double)totalKesulitan / jumlah;

    printf("\n=== REKAP STATISTIK TUGAS ===\n");
    printf("Total tugas tersimpan      : %d\n", jumlah);
    printf("Tugas Prioritas Utama      : %d\n", jumlahPrioritasUtama);
    printf("Rata-rata tingkat kesulitan: %.2f / 5.00 (%s)\n",
           rataKesulitan, keteranganRataKesulitan(rataKesulitan));

    printf("\nDaftar Tugas Prioritas Utama:\n");
    if (jumlahPrioritasUtama == 0) {
        printf("  - Tidak ada tugas berstatus Kritis saat ini.\n");
    } else {
        for (int i = 0; i < jumlah; i++) {
            if (strcmp(daftar[i].status, "Kritis") == 0) {
                printf("  - %s (%s | Skor: %d | Sisa: %d hari)\n",
                       daftar[i].namaTugas,
                       daftar[i].mataKuliah,
                       daftar[i].skorPrioritas,
                       daftar[i].sisaHari);
            }
        }
    }

    printf("\nTugas paling mendesak      : %s (%s | Skor: %d | Sisa: %d hari)\n",
           daftar[idxMendesak].namaTugas,
           daftar[idxMendesak].mataKuliah,
           daftar[idxMendesak].skorPrioritas,
           daftar[idxMendesak].sisaHari);
}

void tampilkanMenu(void) {
    printf("\n=== SISTEM MANAJEMEN PRIORITAS TUGAS ===\n");
    printf("1. Tambah tugas\n");
    printf("2. Tampilkan semua tugas\n");
    printf("3. Urutkan berdasarkan prioritas\n");
    printf("4. Cari tugas berdasarkan mata kuliah\n");
    printf("5. Tampilkan rekap statistik\n");
    printf("0. Keluar\n");
    printf("Pilih menu: ");
}