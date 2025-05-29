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
    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, pasien_login->id);

    if (!dp || strlen(dp->penyakit_terdiagnosis) == 0) {
        printf("Anda belum memiliki diagnosis penyakit atau resep obat.\n");
        return;
    }

    if (dp->jumlah_resep == 0) {
        printf("Anda belum memiliki resep obat dari dokter. Silakan minta dokter untuk NGOBATIN Anda terlebih dahulu.\n");
        return;
    }

    // print daftar obat yang belum diminum
    printf("\n============ DAFTAR OBAT ============\n");
    int daftar_idx[dp->jumlah_resep];
    int count = 0;
    for (int i = 0; i < dp->jumlah_resep; i++) {
        bool sudah_diminum = false;
        for (int j = 0; j < dp->jumlah_diminu; j++) {
            if (check_case(dp->resep_obat[i], dp->obat_diminu[j])) {
                sudah_diminum = true;
                break;
            }
        }
        if (!sudah_diminum) {
            printf("%d. %s\n", count + 1, dp->resep_obat[i]);
            daftar_idx[count++] = i; // save indeks riyal
        }
    }

    if (count == 0) {
        printf("Semua obat sudah diminum.\n");
        printf("Silakan gunakan perintah PULANGDOK untuk memeriksa status kesembuhan Anda.\n");
        return;
    }

    printf(">>> Pilih obat untuk diminum: ");
    char input[10];
    fgets(input, sizeof(input), stdin);
    strip_newline(input);
    trim(input);

    int pilihan = atoi(input);
    if (pilihan < 1 || pilihan > count) {
        printf("\nPilihan nomor tidak tersedia!\n");
        return;
    }

    int index_asli = daftar_idx[pilihan - 1];
    char *nama_obat = dp->resep_obat[index_asli];

    // ini buat masuk ke daftar diminum
    strncpy(dp->obat_diminu[dp->jumlah_diminu], nama_obat, MAX_FIELD_LENGTH - 1);
    dp->obat_diminu[dp->jumlah_diminu][MAX_FIELD_LENGTH - 1] = '\0';
    dp->jumlah_diminu++;

    printf("\nGLEKGLEKGLEK... %s berhasil diminum!!!\n\n", nama_obat);

    // print status terkini
    printf("=== STATUS OBAT ===\n");
    printf("Obat yang belum diminum:\n");
    count = 0;
    for (int i = 0; i < dp->jumlah_resep; i++) {
        bool sudah_diminum = false;
        for (int j = 0; j < dp->jumlah_diminu; j++) {
            if (check_case(dp->resep_obat[i], dp->obat_diminu[j])) {
                sudah_diminum = true;
                break;
            }
        }
        if (!sudah_diminum) {
            printf("%d. %s\n", ++count, dp->resep_obat[i]);
        }
    }
    if (count == 0) {
        printf("- Tidak ada, semua obat sudah diminum.\n");
    }

    printf("\nObat yang sudah diminum (%d/%d):\n", dp->jumlah_diminu, dp->jumlah_resep);
    if (dp->jumlah_diminu == 0) {
        printf("- Belum ada obat yang diminum.\n");
    } else {
        for (int i = 0; i < dp->jumlah_diminu; i++) {
            printf("- %s\n", dp->obat_diminu[i]);
        }
    }
}

void fitur_minum_penawar(User *pasien_login, DiagnosaList *diag_list) {
    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, pasien_login->id);

    if (!dp || strlen(dp->penyakit_terdiagnosis) == 0) {
        printf("Anda belum memiliki diagnosis penyakit.\n");
        return;
    }

    if (dp->jumlah_diminu == 0) {
        printf("Perut kosong!! Belum ada obat yang dimakan.\n");
        return;
    }

    char obat_keluar[MAX_FIELD_LENGTH];
    strncpy(obat_keluar, dp->obat_diminu[dp->jumlah_diminu - 1], MAX_FIELD_LENGTH - 1);
    obat_keluar[MAX_FIELD_LENGTH - 1] = '\0';
    strip_newline(obat_keluar);
    trim(obat_keluar);
    remove_nonprintable(obat_keluar);
    dp->jumlah_diminu--;
    printf("\nUwekkk!!! %s keluar dan kembali ke inventory\n", obat_keluar);

    printf("\n=== STATUS OBAT ===\n");
    printf("Obat yang belum diminum:\n");
    int count = 1;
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
            printf("%d. %s\n", count++, dp->resep_obat[i]);
            ada_obat_belum_diminum = true;
        }
    }
    if (!ada_obat_belum_diminum) {
        printf("- Tidak ada, semua obat sudah diminum.\n");
    }

    printf("\nObat yang sudah diminum (%d/%d):\n", dp->jumlah_diminu, dp->jumlah_resep);
    if (dp->jumlah_diminu == 0) {
        printf("- Belum ada obat yang diminum.\n");
    } else {
        for (int i = 0; i < dp->jumlah_diminu; i++) {
            printf("- %s\n", dp->obat_diminu[i]);
        }
    }
}