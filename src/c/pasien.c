#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "header/pasien.h"
#include "header/user.h"
#include "header/queueLL.h"
#include "header/utils.h"
#include "header/ui.h"

void daftar_checkup(User *pasien, Denah *denah, UserList *user_list) {
    // Validasi: sudah berada di ruangan atau antrian
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            if (r->is_terisi) {
                if (isInQueueLL(&r->antrian, pasien->id)) {
                    printMerah("\n[!] Anda sudah berada dalam antrian di salah satu ruangan. Silakan tunggu giliran Anda sebelum mendaftar lagi.\n");
                    return;
                }
                for (int k = 0; k < r->jumlah_pasien; k++) {
                    if (r->pasien[k].pasien.id == pasien->id) {
                        printMerah("\n[!] Anda sudah berada di dalam salah satu ruangan. Tidak perlu mendaftar ulang.\n");
                        return;
                    }
                }
            }
        }
    }

    // Input data kesehatan
    printBold("\nSilakan isi data kesehatan Anda!\n");
    printBold("\n📝 FORMULIR DAFTAR CHECK-UP\n");
    printCyanBold("• Suhu tubuh (°C)                : "); scanf("%f", &pasien->suhu_tubuh);
    printCyanBold("• Tekanan darah sistolik (mmHg)  : "); scanf("%d", &pasien->tekanan_darah_sistolik);
    printCyanBold("• Tekanan darah diastolik (mmHg) : "); scanf("%d", &pasien->tekanan_darah_diastolik);
    printCyanBold("• Detak jantung (bpm)            : "); scanf("%d", &pasien->detak_jantung);
    printCyanBold("• Saturasi oksigen (%%)          : "); scanf("%f", &pasien->saturasi_oksigen);
    printCyanBold("• Kadar gula darah (mg/dL)       : "); scanf("%d", &pasien->kadar_gula_darah);
    printCyanBold("• Berat badan (kg)               : "); scanf("%f", &pasien->berat_badan);
    printCyanBold("• Tinggi badan (cm)              : "); scanf("%d", &pasien->tinggi_badan);
    printCyanBold("• Kolesterol total (mg/dL)       : "); scanf("%d", &pasien->kadar_kolesterol);
    printCyanBold("• LDL Kolesterol (mg/dL)         : "); scanf("%d", &pasien->kadar_kolesterol_ldl);
    printCyanBold("• Trombosit (/µL)                : "); scanf("%d", &pasien->trombosit);
    while ((getchar()) != '\n'); // flush newline

    // Cek jumlah ruangan
    int jumlah_ruangan_terisi = 0;
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            if (denah->matrix[i][j].is_terisi) jumlah_ruangan_terisi++;
        }
    }

    if (jumlah_ruangan_terisi == 0) {
        printMerah("\n[!] Tidak ada dokter yang tersedia saat ini!\n");
        return;
    }

    // Tampilkan daftar ruangan & dokter
    printBold("\nDaftar Dokter yang Tersedia:\n");
    int idx = 1;
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            if (r->is_terisi) {
                printf(" [%d] Ruangan ", idx); printKuningBold(r->id);
                printBold(" - Dokter: "); printKuningBold(r->dokter.nama);
                printBold(" (Antrian: "); printf("%d", lengthQueueLL(&r->antrian));
                printBold(" orang) - Aura: ");
                User *dok = get_user_by_id(user_list, r->dokter.id);
                if (dok != NULL) {
                    printf("%d\n", dok->aura);
                } else {
                    printf("-\n");
                }
                idx++;
            }
        }
    }

    // Input pilihan ruangan
    int pilihan;
    printBold("\n>>> Pilih nomor ruangan (1–"); printf("%d", jumlah_ruangan_terisi); printBold("): ");
    scanf("%d", &pilihan);
    while ((getchar()) != '\n');

    if (pilihan < 1 || pilihan > jumlah_ruangan_terisi) {
        printMerah("Pilihan tidak valid.\n");
        return;
    }

    // Proses masuk ruangan atau antri
    idx = 1;
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            if (r->is_terisi) {
                if (idx == pilihan) {
                    if (r->jumlah_pasien < r->kapasitas && isEmptyLL(&r->antrian)) {
                        r->pasien[r->jumlah_pasien++].pasien = *pasien;
                        printBold("\n☑️  Anda langsung masuk ke dalam ruangan untuk check-up!\n");
                    } else {
                        enqueueLL(&r->antrian, *pasien);
                        printBold("\n☑️  Pendaftaran check-up berhasil! Anda masuk ke dalam antrian.\n");
                    }
                    printBold("\n🩺  CHECK-UP CARD\n");
                    printBold("───────────────────────────────────────\n");
                    printBold("👤 Nama     : "); printKuningBold(pasien->username); printf("\n");
                    printBold("🆔 ID       : "); printf("%d\n", pasien->id);
                    printBold("🧑‍⚕️ Dokter   : "); printKuningBold(r->dokter.nama); printf("\n");
                    printBold("🏥 Ruangan  : "); printKuningBold(r->id); printf("\n");

                    printBold("\n📋 Data Pemeriksaan:\n");
                    printBold("• Suhu tubuh              : "); printf("%.1f °C\n", pasien->suhu_tubuh);
                    printBold("• Tekanan sistolik        : "); printf("%d mmHg\n", pasien->tekanan_darah_sistolik);
                    printBold("• Tekanan diastolik       : "); printf("%d mmHg\n", pasien->tekanan_darah_diastolik);
                    printBold("• Detak jantung           : "); printf("%d bpm\n", pasien->detak_jantung);
                    printBold("• Saturasi oksigen        : "); printf("%.1f %%\n", pasien->saturasi_oksigen);
                    printBold("• Gula darah              : "); printf("%d mg/dL\n", pasien->kadar_gula_darah);
                    printBold("• Berat badan             : "); printf("%.1f kg\n", pasien->berat_badan);
                    printBold("• Tinggi badan            : "); printf("%d cm\n", pasien->tinggi_badan);
                    printBold("• Kolesterol              : "); printf("%d mg/dL\n", pasien->kadar_kolesterol);
                    printBold("• LDL Kolesterol          : "); printf("%d mg/dL\n", pasien->kadar_kolesterol_ldl);
                    printBold("• Trombosit               : "); printf("%d /µL\n", pasien->trombosit);

                    printBold("\n📌 Posisi Antrian Anda: ");
                    if (r->jumlah_pasien > 0 && r->pasien[r->jumlah_pasien - 1].pasien.id == pasien->id) {
                        printKuningBold("Sedang dalam pemeriksaan\n");
                    } else {
                        char posisi[10]; sprintf(posisi, "%d", lengthQueueLL(&r->antrian));
                        printKuningBold(posisi); printf("\n");
                    }

                    printBold("───────────────────────────────────────\n");

                    return;
                }
                idx++;
            }
        }
    }
}

void fitur_minum_obat(User *pasien_login, DiagnosaList *diag_list, MapPenyakit *map_penyakit) {
    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, pasien_login->id);

    if (!dp || strlen(dp->penyakit_terdiagnosis) == 0) {
        printMerah("\n[!] Anda belum memiliki diagnosis penyakit atau resep obat.\n");
        return;
    }

    if (dp->jumlah_resep == 0) {
        printMerah("\n[!] Anda belum memiliki resep obat dari dokter.\n");
        printBold("Silakan minta dokter untuk perintah "); printKuningBold("NGOBATIN"); printf(".\n");
        return;
    }

    printBold("\n💊  KARTU DAFTAR OBAT\n");
    printBold("───────────────────────────────────────\n");
    printBold("👤 Pasien     : "); printKuningBold(pasien_login->username); printf("\n");
    printBold("🦠 Diagnosis  : "); printKuningBold(dp->penyakit_terdiagnosis); printf("\n");

    int daftar_idx[dp->jumlah_resep];
    int count = 0;

    for (int i = 0; i < dp->jumlah_resep; i++) {
        bool sudah_diminum = false;

        for (int j = 0; j < dp->jumlah_diminu; j++) {
            if (strcasecmp(dp->resep_obat[i], dp->obat_diminu[j]) == 0) {
                sudah_diminum = true;
                break;
            }
        }

        if (!sudah_diminum) {
            printf("  %d. ", count + 1);
            printKuningBold(dp->resep_obat[i]);
            printf("\n");
            daftar_idx[count++] = i;
        }
    }

    printBold("───────────────────────────────────────\n");

    if (count == 0) {
        printBold("\nSemua obat sudah diminum.\n");
        printBold("Gunakan perintah "); printKuningBold("PULANGDOK"); printBold(" untuk memeriksa status kesembuhan.\n");
        return;
    }

    printCyanBold("\nPilih obat untuk diminum: ");
    char input[10];
    fgets(input, sizeof(input), stdin);
    strip_newline(input);
    trim(input);

    int pilihan = atoi(input);
    if (pilihan < 1 || pilihan > count) {
        printMerah("\n[!] Pilihan nomor tidak tersedia!\n");
        return;
    }

    int index_asli = daftar_idx[pilihan - 1];
    strncpy(dp->obat_diminu[dp->jumlah_diminu], dp->resep_obat[index_asli], MAX_FIELD_LENGTH - 1);
    dp->obat_diminu[dp->jumlah_diminu][MAX_FIELD_LENGTH - 1] = '\0';
    dp->jumlah_diminu++;

    printBold("\nGLEKGLEKGLEK... Obat berhasil diminum 🤤\n");

    printBold("\n📋 STATUS OBAT PASIEN\n");
    printBold("───────────────────────────────────────\n");

    int jumlah_belum = 0;
    printBold("Obat yang belum diminum:\n");
    for (int i = 0; i < dp->jumlah_resep; i++) {
        bool sudah_diminum = false;
        for (int j = 0; j < dp->jumlah_diminu; j++) {
            if (strcasecmp(dp->resep_obat[i], dp->obat_diminu[j]) == 0) {
                sudah_diminum = true;
                break;
            }
        }

        if (!sudah_diminum) {
            printf("  %d. ", ++jumlah_belum);
            printKuningBold(dp->resep_obat[i]);
            printf("\n");
        }
    }

    printBold("───────────────────────────────────────\n");
    if (jumlah_belum == 0) {
        printBold("- Tidak ada, semua obat sudah diminum.\n");
    }

    printBold("\nObat yang sudah diminum (");
    printf("%d/%d", dp->jumlah_diminu, dp->jumlah_resep);
    printBold("):\n");

    if (dp->jumlah_diminu == 0) {
        printBold("- Belum ada obat yang diminum.\n");
    } else {
        for (int i = 0; i < dp->jumlah_diminu; i++) {
            printf("  - ");
            printKuningBold(dp->obat_diminu[i]);
            printf("\n");
        }
    }
}

void fitur_minum_penawar(User *pasien_login, DiagnosaList *diag_list) {
    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, pasien_login->id);

    if (!dp || strlen(dp->penyakit_terdiagnosis) == 0) {
        printMerah("\n[!] Anda belum memiliki diagnosis penyakit.\n");
        return;
    }
    // fix: cek validasi udh diobatin belum
    if (dp->jumlah_resep == 0) {
        printMerah("\n[!] Anda belum diberikan obat oleh dokter.\n");
        return;
    }

    if (dp->jumlah_diminu == 0) {
        printMerah("\n[!] Perutmu kosong nih! Belum ada obat yang diminum.\n");
        return;
    }

    // Ambil nama obat terakhir & hapus dari stack
    char obat_keluar[MAX_FIELD_LENGTH];
    strncpy(obat_keluar, dp->obat_diminu[dp->jumlah_diminu - 1], MAX_FIELD_LENGTH - 1);
    obat_keluar[MAX_FIELD_LENGTH - 1] = '\0';
    strip_newline(obat_keluar);
    trim(obat_keluar);
    remove_nonprintable(obat_keluar);
    dp->jumlah_diminu--;

    printBold("\nHUWEKKKKKK 🤢🤮\n");
    printBold("Obat berhasil dikeluarkan.\n");

    printBold("\n💊  OBAT DIBATALKAN\n");
    printBold("───────────────────────────────────────\n");
    printBold("👤 Pasien     : "); printKuningBold(pasien_login->username); printf("\n");
    printBold("🦠 Diagnosis  : "); printKuningBold(dp->penyakit_terdiagnosis); printf("\n");
    printBold("🧪 Obat OUT   : "); printKuningBold(obat_keluar); printf("\n");

    printBold("\n📋 STATUS OBAT PASIEN\n");

    int jumlah_belum = 0;
    printBold("Obat yang belum diminum:\n");
    for (int i = 0; i < dp->jumlah_resep; i++) {
        bool sudah_diminum = false;
        for (int j = 0; j < dp->jumlah_diminu; j++) {
            if (check_case(dp->resep_obat[i], dp->obat_diminu[j])) {
                sudah_diminum = true;
                break;
            }
        }
        if (!sudah_diminum) {
            printf("  %d. ", ++jumlah_belum);
            printKuningBold(dp->resep_obat[i]);
            printf("\n");
        }
    }
    if (jumlah_belum == 0) {
        printBold("- Tidak ada, semua obat sudah diminum.\n");
    }

    printBold("\nObat yang sudah diminum (");
    printf("%d/%d", dp->jumlah_diminu, dp->jumlah_resep);
    printBold("):\n");

    if (dp->jumlah_diminu == 0) {
        printBold("- Belum ada obat yang diminum.\n");
    } else {
        for (int i = 0; i < dp->jumlah_diminu; i++) {
            printf("  - ");
            printKuningBold(dp->obat_diminu[i]);
            printf("\n");
        }
    }
}