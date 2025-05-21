#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/menu_user.h"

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
            printf("========================================================\n");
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
        printf("========================================================\n");
        for (int i = 0; i < user_list->size; i++) {
            if (check_case(user_list->data[i].username, buffer)) {
                printf("%-3d | %-16s  | %-13s  | %-13s\n", 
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
            for (int i = 0; i < count - 1; i++) {
                for (int j = i + 1; j < count; j++) {
                    if ((sort_order == 1 && pasien_ditemukan[i].id > pasien_ditemukan[j].id) ||
                        (sort_order == 2 && pasien_ditemukan[i].id < pasien_ditemukan[j].id)) {
                        User temp = pasien_ditemukan[i];
                        pasien_ditemukan[i] = pasien_ditemukan[j];
                        pasien_ditemukan[j] = temp;
                    }
                }
            }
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