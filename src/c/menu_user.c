#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/menu_user.h"
#include "../header/queueLL.h"

void lihat_user(UserList *list, const char *filterRole) {
    char buffer[64];
    int byName = 0, ascending = 1;

    printf("Urutkan berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    int by = atoi(buffer);
    
    while(by != 1 && by != 2){
        printf("Input tidak valid, silahkan masukkan berikan masukan ulang!\n\n");
        printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        by = atoi(buffer);
    }
    if (by == 2) byName = 1;
    
    printf("Urutan sort?\n");
    printf("1. ASC (A-Z/kecil ke besar)\n");
    printf("2. DESC (Z-A/besar ke kecil)\n");
    printf(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    int order = atoi(buffer);
    
    while(order != 1 && order != 2){
        printf("Input tidak valid, silahkan masukkan berikan masukan ulang!\n\n");
        printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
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
        printf("\n=== DAFTAR DOKTER ===\n");
        printf("ID  | Nama\n");
        printf("----------------\n");
        for (int i = 0; i < count; i++) {
            printf("%-3d | %s\n", filtered[i].id, filtered[i].username);
        }
    } else if (strcmp(filterRole, "Pasien") == 0) {
        printf("\n=== DAFTAR PASIEN ===\n");
        printf("ID  | Nama              | Penyakit\n");
        printf("-----------------------------------\n");
        for (int i = 0; i < count; i++) {
            printf("%-3d | %-16s  | %s\n", 
                  filtered[i].id, 
                  filtered[i].username, 
                  filtered[i].riwayat_penyakit[0] ? filtered[i].riwayat_penyakit : "-");
        }
    } else {
        printf("\n=== DAFTAR SEMUA USER ===\n");
        printf("ID  | Nama              | Role      | Penyakit\n");
        printf("-----------------------------------------------\n");
        for (int i = 0; i < count; i++) {
            printf("%-3d | %-16s  | %-8s  | %s\n", 
                  filtered[i].id, 
                  filtered[i].username, 
                  filtered[i].role,
                  filtered[i].riwayat_penyakit[0] ? filtered[i].riwayat_penyakit : "-");
        }
    }
}

void cariUser(UserList *user_list){
    char buffer[64];
    int input = 0;

    printf("Cari Berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    buffer[strcspn(buffer, "\n")] = '\0';
    input = atoi(buffer);

    if (input == 1) {
        printf("\n>>> Masukan nomor ID user: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        buffer[strcspn(buffer, "\n")] = '\0';
        int id = atoi(buffer);

        int idx = binarySearch(*user_list, 0, user_list->size - 1, id);
        if (idx != -1) {
            printf("\nMenampilkan pengguna dengan nomor ID %d\n", id);
            printf("ID  | Nama              | Role          | Penyakit      \n");
            printf("---------------------------------------------------\n");
            printf("%-3d | %-16s  | %-13s | %-13s\n", 
                user_list->data[idx].id,
                user_list->data[idx].username,
                user_list->data[idx].role,
                user_list->data[idx].riwayat_penyakit[0] ? 
                user_list->data[idx].riwayat_penyakit : "-");
        } else {
            printf("\nTidak ditemukan pengguna dengan ID %d!\n", id);
        }
    }
    else if (input == 2) {
        printf("\n>>> Masukan nama user: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        buffer[strcspn(buffer, "\n")] = '\0';

        int found = 0;
        printf("ID  | Nama              | Role          | Penyakit      \n");
        printf("---------------------------------------------------\n");
        for (int i = 0; i < user_list->size; i++) {
            if (check_case(user_list->data[i].username, buffer)) {
                printf("%-3d | %-16s  | %-13s | %-13s\n", 
                    user_list->data[i].id,
                    user_list->data[i].username,
                    user_list->data[i].role,
                    user_list->data[i].riwayat_penyakit[0] ? 
                    user_list->data[i].riwayat_penyakit : "-");
                found = 1;
            }
        }

        if (!found) {
            printf("\nTidak ditemukan pengguna dengan nama %s!\n", buffer);
        }
    }
    else {
        printf("Pilihan tidak valid!\n");
    }
}

void cariPasien(UserList *user_list){
    char buffer[64];
    char penyakit[64];
    int input = 0;

    printf("Cari Berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf("3. Penyakit\n");
    printf(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    buffer[strcspn(buffer, "\n")] = '\0';
    input = atoi(buffer);

    if (input == 1) {
        printf("\n>>> Masukkan nomor ID pasien: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int id = atoi(buffer);

        for (int i = 0; i < user_list->size; i++) {
            if (user_list->data[i].id == id && strcmp(user_list->data[i].role, "Pasien") == 0) {
                printf("ID | Nama           | Penyakit\n");
                printf("-------------------------------\n");
                printf("%-2d | %-14s | %s\n", user_list->data[i].id, user_list->data[i].username,
                       user_list->data[i].riwayat_penyakit[0] ? user_list->data[i].riwayat_penyakit : "-");
                return;
            }
        }
        printf("Pasien dengan ID %d tidak ditemukan!\n", id);
    }
    else if (input == 2) {
        printf("\n>>> Masukkan nama pasien: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        buffer[strcspn(buffer, "\n")] = '\0';

        for (int i = 0; i < user_list->size; i++) {
            if (check_case(user_list->data[i].username, buffer) &&
                strcmp(user_list->data[i].role, "Pasien") == 0) {
                printf("ID | Nama           | Penyakit\n");
                printf("-------------------------------\n");
                printf("%-2d | %-14s | %s\n", user_list->data[i].id, user_list->data[i].username,
                       user_list->data[i].riwayat_penyakit[0] ? user_list->data[i].riwayat_penyakit : "-");
                return;
            }
        }
        printf("Pasien dengan nama %s tidak ditemukan!\n", buffer);
    }
    else if (input == 3) {
        printf("\n>>> Masukkan nama penyakit: ");
        if (!fgets(penyakit, sizeof(penyakit), stdin)) return;
        penyakit[strcspn(penyakit, "\n")] = '\0';

        printf("\nUrutkan berdasarkan?\n");
        printf("1. ID\n");
        printf("2. Nama\n");
        printf(">>> Pilihan: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int pilihan_urut = atoi(buffer);

        printf("Urutan?\n1. ASC (A-Z / kecil ke besar)\n2. DESC (Z-A / besar ke kecil)\n>>> Pilihan: ");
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
            printf("Tidak ditemukan pasien dengan penyakit %s!\n", penyakit);
            return; 
        }

        if (pilihan_urut == 1) {
            sort_by_id(pasien_ditemukan, count, sort_order == 1);
        } else if (pilihan_urut == 2) {
            sort_by_name(pasien_ditemukan, count, sort_order == 1);
        }

        printf("\nMenampilkan pasien dengan penyakit %s:\n", penyakit);
        printf("ID | Nama           | Penyakit\n");
        printf("-------------------------------\n");
        for (int i = 0; i < count; i++) {
            printf("%-2d | %-14s | %s\n", pasien_ditemukan[i].id, pasien_ditemukan[i].username,
                   pasien_ditemukan[i].riwayat_penyakit);
        }
    }
    else {
        printf("Pilihan tidak valid!\n");
    }
}

void cariDokter(UserList *user_list){
    char buffer[64];
    int input = 0;

    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf(">>> Pilihan: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return;
    buffer[strcspn(buffer, "\n")] = '\0';
    input = atoi(buffer);

    if (input == 1) {
        printf("\n>>> Masukkan nomor ID dokter: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int id = atoi(buffer);

        for (int i = 0; i < user_list->size; i++) {
            if (user_list->data[i].id == id && strcmp(user_list->data[i].role, "Dokter") == 0) {
                printf("ID | Nama\n");
                printf("-----------\n");
                printf("%-2d | %s\n", user_list->data[i].id, user_list->data[i].username);
                return;
            }
        }
        printf("Dokter dengan ID %d tidak ditemukan!\n", id);
    }
    else if (input == 2) {
        printf("\n>>> Masukkan nama dokter: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        buffer[strcspn(buffer, "\n")] = '\0';

        for (int i = 0; i < user_list->size; i++) {
            if (check_case(user_list->data[i].username, buffer) &&
                strcmp(user_list->data[i].role, "Dokter") == 0) {
                printf("ID | Nama\n");
                printf("-----------\n");
                printf("%-2d | %s\n", user_list->data[i].id, user_list->data[i].username);
                return;
            }
        }
        printf("Dokter dengan nama %s tidak ditemukan!\n", buffer);
    }
    else {
        printf("Pilihan tidak valid!\n");
    }
}

void lihat_antrian_pasien(UserList *user_list, Denah *denah, int pasien_id) {
    // Cari pasien dalam antrian di semua ruangan
    int found = 0;
    
    for (int i = 0; i < denah->baris && !found; i++) {
        for (int j = 0; j < denah->kolom && !found; j++) {
            Ruangan *r = &denah->matrix[i][j];
            
            // Cek pasien dalam ruangan
            for (int k = 0; k < r->jumlah_pasien; k++) {
                if (r->pasien[k].pasien.id == pasien_id) {
                    printf("\nStatus antrian Anda:\n");
                    printf("Dokter: %s\n", r->dokter.nama);
                    printf("Ruangan: %s\n", r->id);
                    printf("Posisi antrian: Sedang dalam pemeriksaan\n");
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
                        printf("\nStatus antrian Anda:\n");
                        printf("Dokter: %s\n", r->dokter.nama);
                        printf("Ruangan: %s\n", r->id);
                        printf("Posisi antrian: %d\n", posisi);
                        found = 1;
                        free(node);
                        return;
                    }
                    
                    posisi++;
                }
            }
        }
    }
    
    if (!found) {
        printf("\nAnda belum terdaftar dalam antrian check-up!\n");
        printf("Silakan daftar terlebih dahulu dengan command DAFTAR_CHECKUP.\n");
    }
}