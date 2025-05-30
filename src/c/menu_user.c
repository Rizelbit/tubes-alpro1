#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/menu_user.h"
#include "header/queueLL.h"
#include "header/ui.h"

void lihat_user(UserList *list, const char *filterRole) {
    char buffer[64];
    int byName = 0, ascending = 1;

    printBold("Urutkan berdasarkan?\n");
    printBold("1. ID\n");
    printBold("2. Nama\n");
    printCyanBold(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    int by = atoi(buffer);

    while (by != 1 && by != 2) {
        printMerah("[!] Input tidak valid, silakan masukkan ulang!\n\n");
        printBold("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        by = atoi(buffer);
    }
    if (by == 2) byName = 1;

    printBold("Urutan sort?\n");
    printBold("1. ASC (A-Z/kecil ke besar)\n");
    printBold("2. DESC (Z-A/besar ke kecil)\n");
    printCyanBold(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    int order = atoi(buffer);

    while (order != 1 && order != 2) {
        printMerah("[!] Input tidak valid, silakan masukkan ulang!\n\n");
        printBold("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        order = atoi(buffer);
    }
    ascending = (order == 1);

    User filtered[MAX_USERS];
    int count = 0;
    for (int i = 0; i < list->size; i++) {
        if (strcmp(filterRole, "ALL") == 0 || strcmp(list->data[i].role, filterRole) == 0) {
            filtered[count++] = list->data[i];
        }
    }

    if (byName) {
        sort_by_name(filtered, count, ascending);
    } else {
        sort_by_id(filtered, count, ascending);
    }

    if (strcmp(filterRole, "Dokter") == 0) {
        printBold("\n\U0001F9D1‍⚕️ DAFTAR DOKTER\n");
        printBold("──────────────\n");
        printBold("ID  | Nama\n");
        printBold("──────────────\n");
        for (int i = 0; i < count; i++) {
            printf("%-3d | ", filtered[i].id);
            printKuningBold(filtered[i].username);
            printf("\n");
        }
    } else if (strcmp(filterRole, "Pasien") == 0) {
        
        printBold("\n👤 DAFTAR PASIEN\n");
        printBold("────────────────────────────────────\n");
        printBold("ID  | Nama              | Penyakit\n");
        printBold("────────────────────────────────────\n");
        for (int i = 0; i < count; i++) {
            printf("%-3d | %-17s | ", filtered[i].id, filtered[i].username);
            printKuningBold(filtered[i].riwayat_penyakit[0] ? filtered[i].riwayat_penyakit : "-");
            printf("\n");
        }
    } else {
        printBold("\n👥 DAFTAR SEMUA USER\n");
        printBold("────────────────────────────────────────────────\n");
        printBold("ID  | Nama              | Role      | Penyakit\n");
        printBold("────────────────────────────────────────────────\n");
        for (int i = 0; i < count; i++) {
            printf("%-3d | %-17s | %-9s | ", 
                   filtered[i].id, filtered[i].username, filtered[i].role);
            printKuningBold(filtered[i].riwayat_penyakit[0] ? filtered[i].riwayat_penyakit : "-");
            printf("\n");
        }
    }
}

void cariUser(UserList *user_list) {
    char buffer[64];
    int input = 0;

    printBold("Cari Berdasarkan?\n");
    printBold("1. ID\n");
    printBold("2. Nama\n");
    printCyanBold(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    buffer[strcspn(buffer, "\n")] = '\0';
    input = atoi(buffer);

    if (input == 1) {
        printCyanBold("\n>>> Masukkan nomor ID user: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        buffer[strcspn(buffer, "\n")] = '\0';
        int id = atoi(buffer);

        int idx = binarySearch(*user_list, 0, user_list->size - 1, id);
        if (idx != -1) {
            printBold("\nMenampilkan pengguna dengan nomor ID ");
            printf("%d\n", id);

            printBold("ID  | Nama              | Role          | Penyakit\n");
            printBold("────────────────────────────────────────────────────────\n");

            printf("%-3d | %-17s | %-13s | ",
                   user_list->data[idx].id,
                   user_list->data[idx].username,
                   user_list->data[idx].role);
            printKuningBold(user_list->data[idx].riwayat_penyakit[0] ?
                            user_list->data[idx].riwayat_penyakit : "-");
            printf("\n");
        } else {
            printMerah("\nTidak ditemukan pengguna dengan ID ");
            printf("%s", buffer);
            printMerah("!\n");
        }
    }
    else if (input == 2) {
        printCyanBold("\n>>> Masukkan nama user: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        buffer[strcspn(buffer, "\n")] = '\0';

        int found = 0;
        printBold("ID  | Nama              | Role          | Penyakit\n");
        printBold("────────────────────────────────────────────────────────\n");

        for (int i = 0; i < user_list->size; i++) {
            if (check_case(user_list->data[i].username, buffer)) {
                printf("%-3d | %-17s | %-13s | ",
                       user_list->data[i].id,
                       user_list->data[i].username,
                       user_list->data[i].role);
                printKuningBold(user_list->data[i].riwayat_penyakit[0] ?
                                user_list->data[i].riwayat_penyakit : "-");
                printf("\n");
                found = 1;
            }
        }

        if (!found) {
            printMerah("\n[!] Tidak ditemukan pengguna dengan nama ");
            printKuningBold(buffer);
            printMerah("!\n");
        }
    }
    else {
        printMerah("[!] Pilihan tidak valid!\n");
    }
}

void cariPasien(UserList *user_list) {
    char buffer[64];
    char penyakit[64];
    int input = 0;

    printBold("Cari Berdasarkan?\n");
    printBold("1. ID\n");
    printBold("2. Nama\n");
    printBold("3. Penyakit\n");
    printCyanBold(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    buffer[strcspn(buffer, "\n")] = '\0';
    input = atoi(buffer);

    if (input == 1) {
        printCyanBold("\n>>> Masukkan nomor ID pasien: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int id = atoi(buffer);

        for (int i = 0; i < user_list->size; i++) {
            if (user_list->data[i].id == id && strcmp(user_list->data[i].role, "Pasien") == 0) {
                printBold("ID  | Nama              | Penyakit\n");
                printBold("────────────────────────────────────\n");

                printf("%-3d | %-17s | ", user_list->data[i].id, user_list->data[i].username);
                printKuningBold(user_list->data[i].riwayat_penyakit[0] ?
                                user_list->data[i].riwayat_penyakit : "-");
                printf("\n");
                return;
            }
        }
        printMerah("[!] Pasien dengan ID ");
        printf("%s", buffer);
        printMerah(" tidak ditemukan!\n");

    } else if (input == 2) {
        printCyanBold("\n>>> Masukkan nama pasien: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        buffer[strcspn(buffer, "\n")] = '\0';

        int found = 0;
        printBold("ID  | Nama              | Penyakit\n");
        printBold("────────────────────────────────────\n");

        for (int i = 0; i < user_list->size; i++) {
            if (check_case(user_list->data[i].username, buffer) &&
                strcmp(user_list->data[i].role, "Pasien") == 0) {
                printf("%-3d | %-17s | ", user_list->data[i].id, user_list->data[i].username);
                printKuningBold(user_list->data[i].riwayat_penyakit[0] ?
                                user_list->data[i].riwayat_penyakit : "-");
                printf("\n");
                found = 1;
            }
        }

        if (!found) {
            printMerah("[!] Pasien dengan nama ");
            printKuningBold(buffer);
            printMerah(" tidak ditemukan!\n");
        }

    } else if (input == 3) {
        printCyanBold("\n>>> Masukkan nama penyakit: ");
        if (!fgets(penyakit, sizeof(penyakit), stdin)) return;
        penyakit[strcspn(penyakit, "\n")] = '\0';

        printBold("\nUrutkan berdasarkan?\n");
        printBold("1. ID\n");
        printBold("2. Nama\n");
        printCyanBold(">>> Pilihan: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int pilihan_urut = atoi(buffer);

        printBold("Urutan?\n1. ASC (A-Z / kecil ke besar)\n2. DESC (Z-A / besar ke kecil)\n");
        printCyanBold(">>> Pilihan: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int sort_order = atoi(buffer);

        User pasien_ditemukan[100];
        int count = 0;

        for (int i = 0; i < user_list->size; i++) {
            if (strcmp(user_list->data[i].role, "Pasien") == 0 &&
                check_case(user_list->data[i].riwayat_penyakit, penyakit)) {
                pasien_ditemukan[count++] = user_list->data[i];
            }
        }

        if (count == 0) {
            printMerah("[!] Tidak ditemukan pasien dengan penyakit ");
            printKuningBold(penyakit);
            printMerah("!\n");
            return;
        }

        if (pilihan_urut == 1) {
            sort_by_id(pasien_ditemukan, count, sort_order == 1);
        } else if (pilihan_urut == 2) {
            sort_by_name(pasien_ditemukan, count, sort_order == 1);
        }

        printBold("\nMenampilkan pasien dengan penyakit ");
        printKuningBold(penyakit);
        printBold(":\n");
        printBold("ID  | Nama              | Penyakit\n");
        printBold("────────────────────────────────────\n");

        for (int i = 0; i < count; i++) {
            printf("%-3d | %-17s | ", pasien_ditemukan[i].id, pasien_ditemukan[i].username);
            printKuningBold(pasien_ditemukan[i].riwayat_penyakit);
            printf("\n");
        }

    } else {
        printMerah("[!] Pilihan tidak valid!\n");
    }
}

void cariDokter(UserList *user_list) {
    char buffer[64];
    int input = 0;

    printBold("Cari Berdasarkan?\n");
    printBold("1. ID\n");
    printBold("2. Nama\n");
    printCyanBold(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    buffer[strcspn(buffer, "\n")] = '\0';
    input = atoi(buffer);

    if (input == 1) {
        printCyanBold("\n>>> Masukkan nomor ID dokter: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int id = atoi(buffer);

        for (int i = 0; i < user_list->size; i++) {
            if (user_list->data[i].id == id && strcmp(user_list->data[i].role, "Dokter") == 0) {
                printBold("ID  | Nama\n");
                printBold("──────────────\n");
                printf("%-3d | ", user_list->data[i].id);
                printKuningBold(user_list->data[i].username);
                printf("\n");
                return;
            }
        }
        printMerah("[!] Dokter dengan ID ");
        printf("%s", buffer);
        printMerah(" tidak ditemukan!\n");

    } else if (input == 2) {
        printCyanBold("\n>>> Masukkan nama dokter: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        buffer[strcspn(buffer, "\n")] = '\0';

        int found = 0;
        printBold("ID  | Nama\n");
        printBold("──────────────\n");

        for (int i = 0; i < user_list->size; i++) {
            if (check_case(user_list->data[i].username, buffer) &&
                strcmp(user_list->data[i].role, "Dokter") == 0) {
                printf("%-3d | ", user_list->data[i].id);
                printKuningBold(user_list->data[i].username);
                printf("\n");
                found = 1;
            }
        }

        if (!found) {
            printMerah("[!] Dokter dengan nama ");
            printKuningBold(buffer);
            printMerah(" tidak ditemukan!\n");
        }

    } else {
        printMerah("[!] Pilihan tidak valid!\n");
    }
}

void lihat_antrian_pasien(UserList *user_list, Denah *denah, int pasien_id) {
    int found = 0;

    for (int i = 0; i < denah->baris && !found; i++) {
        for (int j = 0; j < denah->kolom && !found; j++) {
            Ruangan *r = &denah->matrix[i][j];

            // Cek pasien dalam ruangan
            for (int k = 0; k < r->jumlah_pasien; k++) {
                if (r->pasien[k].pasien.id == pasien_id) {
                    printBold("\n🩺 Status Antrian Anda\n");
                    printBold("Dokter   : "); printKuningBold(r->dokter.nama); printf("\n");
                    printBold("Ruangan  : "); printKuningBold(r->id); printf("\n");
                    printBold("Posisi   : "); printBold("Sedang dalam pemeriksaan\n");
                    found = 1;
                    return;
                }
            }

            // Cek pasien dalam antrian
            if (!isEmptyLL(&r->antrian)) {
                QueueLL temp = r->antrian;
                int posisi = 1;

                while (!isEmptyLL(&temp)) {
                    PasienNode *node = (PasienNode *)malloc(sizeof(PasienNode));
                    dequeue(&temp, node);
                    User p = node->pasien;

                    if (p.id == pasien_id) {
                        printBold("\n🩺 Status Antrian Anda\n");
                        printBold("Dokter   : "); printKuningBold(r->dokter.nama); printf("\n");
                        printBold("Ruangan  : "); printKuningBold(r->id); printf("\n");
                        printBold("Posisi   : "); printf("%d\n", posisi);
                        free(node);
                        found = 1;
                        return;
                    }

                    posisi++;
                    free(node);
                }
            }
        }
    }

    if (!found) {
        printMerah("\n[!] Anda belum terdaftar dalam antrian check-up!\n");
        printBold("Silakan daftar terlebih dahulu dengan command ");
        printCyanBold("DAFTAR_CHECKUP");
        printf(".\n");
    }
}

