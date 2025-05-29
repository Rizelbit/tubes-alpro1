#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "header/pasien.h"
#include "header/user.h"
#include "header/queueLL.h"
#include "header/utils.h"

void daftar_checkup(User *pasien, Denah *denah) {
    printf("\n=== DAFTAR CHECK-UP ===\n");
    printf("Silakan isi data kesehatan Anda:\n");

    printf("Suhu tubuh: "); scanf("%f", &pasien->suhu_tubuh);
    printf("Tekanan darah sistolik: "); scanf("%d", &pasien->tekanan_darah_sistolik);
    printf("Tekanan darah diastolik: "); scanf("%d", &pasien->tekanan_darah_diastolik);
    printf("Detak jantung: "); scanf("%d", &pasien->detak_jantung);
    printf("Saturasi oksigen: "); scanf("%f", &pasien->saturasi_oksigen);
    printf("Kadar gula darah: "); scanf("%d", &pasien->kadar_gula_darah);
    printf("Berat badan: "); scanf("%f", &pasien->berat_badan);
    printf("Tinggi badan: "); scanf("%d", &pasien->tinggi_badan);
    printf("Kadar kolesterol: "); scanf("%d", &pasien->kadar_kolesterol);
    printf("Kadar kolesterol LDL: "); scanf("%d", &pasien->kadar_kolesterol_ldl);
    printf("Jumlah trombosit: "); scanf("%d", &pasien->trombosit);

    int jumlah_ruangan_terisi = 0;
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            if (denah->matrix[i][j].is_terisi) {
                jumlah_ruangan_terisi++;
            }
        }
    }

    if (jumlah_ruangan_terisi == 0) {
        printf("\nTidak ada dokter yang tersedia saat ini!\n");
        return;
    }

    printf("\nBerikut adalah daftar dokter yang tersedia:\n");
    int idx = 1;
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            if (r->is_terisi) {
                printf("[%d] Ruangan %s - Dokter: %s (Antrian: %d orang)\n", 
                      idx, r->id, r->dokter.nama, lengthQueueLL(&r->antrian));
                idx++;
            }
        }
    }

    int pilihan;
    printf("\nPilih nomor ruangan (1-%d): ", jumlah_ruangan_terisi);
    scanf("%d", &pilihan);
    while ((getchar()) != '\n');

    if (pilihan < 1 || pilihan > jumlah_ruangan_terisi) {
        printf("Pilihan tidak valid.\n");
        return;
    }

    idx = 1;
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            if (r->is_terisi) {
                if (idx == pilihan) {
                    if (!isInQueueLL(&r->antrian, pasien->id)) {
                        enqueueLL(&r->antrian, *pasien);
                        printf("\nPendaftaran check-up berhasil!\n");
                        printf("Anda terdaftar pada antrian %s di ruangan %s.\n", 
                              r->dokter.nama, r->id);
                        printf("Posisi antrian Anda: %d\n", lengthQueueLL(&r->antrian));
                        return;
                    } else {
                        printf("\nAnda sudah berada dalam antrian ruangan %s.\n", r->id);
                        return;
                    }
                }
                idx++;
            }
        }
    }
}

void fitur_minum_obat(User *pasien_login, DiagnosaList *diag_list, MapPenyakit *map_penyakit) {
    printf("\n=== MINUM OBAT ===\n");

    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, pasien_login->id);

    if (!dp || strlen(dp->penyakit_terdiagnosis) == 0) {
        printf("Anda belum memiliki diagnosis penyakit atau resep obat.\n");
        return;
    }

    if (dp->jumlah_resep == 0) {
        printf("Anda belum memiliki resep obat dari dokter. Silakan minta dokter untuk NGOBATIN Anda terlebih dahulu.\n");
        return;
    }

    printf("\n========= DAFTAR OBAT ========\n");

    bool ada_obat_belum_diminum = false;
    for (int i = 0; i < dp->jumlah_resep; i++) {
        bool sudah_diminum = false;
        for (int j = 0; j < dp->jumlah_diminu; j++) {
            if (check_case(dp->resep_obat[i], dp->obat_diminu[j])) {
                sudah_diminum = true;
                break;
            }
        }
        if (!sudah_diminum) {
            printf("%d. %s\n", i + 1, dp->resep_obat[i]);
            ada_obat_belum_diminum = true;
        }
    }

    if (!ada_obat_belum_diminum && dp->jumlah_resep > 0) {
        printf("Semua obat sudah diminum.\n");
        printf("Silakan gunakan perintah PULANGDOK untuk memeriksa status kesembuhan Anda.\n");
        return;
    } else if (dp->jumlah_resep == 0) {
        printf("Tidak ada obat yang diresepkan.\n");
        return;
    }


    char input_obat[MAX_FIELD_LENGTH];
    printf(">>> Pilih obat untuk diminum: ");
    if (!fgets(input_obat, sizeof(input_obat), stdin)) {
        printf("Input tidak valid.\n");
        return;
    }
    strip_newline(input_obat);

    int pilihan_obat_idx = -1;
    bool is_numeric = true;
    for (int i = 0; i < strlen(input_obat); i++) {
        if (!isdigit(input_obat[i])) {
            is_numeric = false;
            break;
        }
    }
    if (is_numeric) {
        pilihan_obat_idx = atoi(input_obat) - 1; // Konversi ke 0-indexed
    }

    char *nama_obat_dipilih = (char *)malloc(MAX_FIELD_LENGTH * sizeof(char));
    if (nama_obat_dipilih == NULL) {
        printf("Gagal alokasi memori.\n");
        return;
    }
    memset(nama_obat_dipilih, 0, MAX_FIELD_LENGTH * sizeof(char));

    bool obat_ditemukan = false;

    if (pilihan_obat_idx >= 0 && pilihan_obat_idx < dp->jumlah_resep) {
        strncpy(nama_obat_dipilih, dp->resep_obat[pilihan_obat_idx], MAX_FIELD_LENGTH - 1);
        nama_obat_dipilih[MAX_FIELD_LENGTH - 1] = '\0';
        obat_ditemukan = true;
    } else {
        // Jika bukan angka, coba cari berdasarkan nama (case-insensitive)
        for (int i = 0; i < dp->jumlah_resep; i++) {
            if (check_case(dp->resep_obat[i], input_obat)) {
                strncpy(nama_obat_dipilih, dp->resep_obat[i], MAX_FIELD_LENGTH - 1);
                nama_obat_dipilih[MAX_FIELD_LENGTH - 1] = '\0';
                obat_ditemukan = true;
                break;
            }
        }
    }
    
    if (!obat_ditemukan) {
        printf("Pilihan obat tidak valid atau tidak ada.\n");
        free(nama_obat_dipilih);
        return;
    }

    for (int i = 0; i < dp->jumlah_diminu; i++) {
        if (check_case(dp->obat_diminu[i], nama_obat_dipilih)) {
            printf("Obat %s sudah diminum sebelumnya.\n", nama_obat_dipilih);
            free(nama_obat_dipilih);
            return;
        }
    }

    if (dp->jumlah_diminu < MAX_OBAT_PER_PASIEN) {
        memset(dp->obat_diminu[dp->jumlah_diminu], 0, sizeof(dp->obat_diminu[dp->jumlah_diminu]));
        strncpy(dp->obat_diminu[dp->jumlah_diminu], nama_obat_dipilih, sizeof(dp->obat_diminu[dp->jumlah_diminu]) - 1);
        dp->obat_diminu[dp->jumlah_diminu][sizeof(dp->obat_diminu[dp->jumlah_diminu]) - 1] = '\0';
        
        dp->jumlah_diminu++;

        printf("GLEK GLEK GLEK... %s berhasil diminum!!!\n", nama_obat_dipilih);
        fflush(stdout);

    } else {
        printf("Anda sudah terlalu banyak minum obat. Tidak bisa menambahkan lagi.\n");
    }

    free(nama_obat_dipilih);

    printf("\n=== STATUS OBAT ===\n");
    printf("========= DAFTAR OBAT ========\n");

    ada_obat_belum_diminum = false;
    for (int i = 0; i < dp->jumlah_resep; i++) {
        bool sudah_diminum = false;
        for (int j = 0; j < dp->jumlah_diminu; j++) {
            if (check_case(dp->resep_obat[i], dp->obat_diminu[j])) {
                sudah_diminum = true;
                break;
            }
        }
        if (!sudah_diminum) {
            printf("%d. %s\n", i + 1, dp->resep_obat[i]);
            ada_obat_belum_diminum = true;
        }
    }
    if (!ada_obat_belum_diminum && dp->jumlah_resep > 0) {
        printf("Semua obat sudah diminum.\n");
    } else if (dp->jumlah_resep == 0) {
        printf("Tidak ada obat yang diresepkan.\n");
    }


    printf("Obat yang sudah diminum (%d/%d):\n", dp->jumlah_diminu, dp->jumlah_resep);
    if (dp->jumlah_diminu == 0) {
        printf("- Belum ada obat yang diminum.\n");
    } else {
        for (int i = 0; i < dp->jumlah_diminu; i++) {
            printf("- %s\n", dp->obat_diminu[i]);
        }
    }
}