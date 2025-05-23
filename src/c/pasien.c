#include <stdio.h>
#include <string.h>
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

void update_pasien_aktif_from_user(PasienPengobatan *pasien, User *user, DiagnosaList *diagnosaList) {
    strcpy(pasien->nama, user->username);

    DiagnosaPasien *d = findDiagnosaByUserId(diagnosaList, user->id);
    if (d != NULL) {
        strcpy(pasien->penyakit, d->penyakit_terdiagnosis);
        pasien->sudah_diagnosis = (d->penyakit_terdiagnosis[0] != '\0') ? 1 : 0;
        pasien->sudah_minum_semua_obat = 0;
        pasien->jumlah_obat_diminum = 0;
        pasien->resep_obat = NULL;
    } else {
        pasien->sudah_diagnosis = 0;
        pasien->penyakit[0] = '\0';
        pasien->sudah_minum_semua_obat = 0;
        pasien->jumlah_obat_diminum = 0;
        pasien->resep_obat = NULL;
    }
}

void pasien_tambah_obat_diminum(PasienPengobatan *pasien, const char *nama_obat) {
    if (pasien->jumlah_obat_diminum < 10) {
        strcpy(pasien->obat_diminum[pasien->jumlah_obat_diminum], nama_obat);
        pasien->jumlah_obat_diminum++;
    }
}

void pasien_tandai_selesai_minum(PasienPengobatan *pasien) {
    pasien->sudah_minum_semua_obat = 1;
}
