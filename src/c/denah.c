#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "header/denah.h"
#include "header/utils.h"
#include "header/queue.h"

#define MAX_PASIEN 10

void init_denah(Denah *denah, const char *config_path, UserList *user_list) {
    FILE *file = fopen(config_path, "r");
    if (!file) {
        perror("Gagal membuka file config");
        return;
    }

    char line[256];

    // Baris 1: ukuran denah
    fgets(line, sizeof(line), file);
    sscanf(line, "%d %d", &denah->baris, &denah->kolom);

    // Baris 2: kapasitas ruangan dan antrian
    fgets(line, sizeof(line), file);
    sscanf(line, "%d %d", &denah->kapasitas_ruangan, &denah->kapasitas_antrian);

    // Baris 3 - 3 + baris*kolom: isi tiap ruangan
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            snprintf(r->id, sizeof(r->id), "%c%d", 'A' + i, j + 1);
            r->kapasitas = denah->kapasitas_ruangan;
            r->jumlah_pasien = 0;
            r->is_terisi = false;
            createQueue(&r->antrian);

            if (!fgets(line, sizeof(line), file)) continue;

            int tokens[100], count = 0;
            char *tok = strtok(line, " ");
            while (tok && count < 100) {
                tokens[count++] = atoi(tok);
                tok = strtok(NULL, " ");
            }

            if (count == 0) continue;

            int id_dokter = tokens[0];
            if (id_dokter != 0) {
                r->dokter.id = id_dokter;
                r->is_terisi = true;
                bool ditemukan = false;
                for (int u = 0; u < user_list->size; u++) {
                    if (user_list->data[u].id == id_dokter && strcmp(user_list->data[u].role, "Dokter") == 0) {
                        snprintf(r->dokter.nama, sizeof(r->dokter.nama), "Dr. %s", user_list->data[u].username);
                        ditemukan = true;
                        break;
                    }
                }
                if (!ditemukan) {
                    r->dokter.id = 0;
                    strcpy(r->dokter.nama, "-");
                    r->is_terisi = false;
                }
            } else {
                r->dokter.id = 0;
                strcpy(r->dokter.nama, "-");
                r->is_terisi = false;
            }
            int pasien_dalam = 0;
            for (int k = 1; k < count; k++) {
                bool is_pasien = false;
                for (int u = 0; u < user_list->size; u++) {
                    if (user_list->data[u].id == tokens[k] && strcmp(user_list->data[u].role, "Pasien") == 0) {
                        is_pasien = true;
                        break;
                    }
                }
                if (!is_pasien) continue;

                if (pasien_dalam < r->kapasitas) {
                    Pasien *p = &r->pasien[pasien_dalam++];
                    p->id = tokens[k]; // pasien valid
                    for (int u = 0; u < user_list->size; u++) {
                        if (user_list->data[u].id == p->id) {
                            strcpy(p->nama, user_list->data[u].username);
                            break;
                        }
                    }
                    r->jumlah_pasien++;
                } else {
                    Pasien p;
                    p.id = tokens[k]; // pasien valid
                    for (int u = 0; u < user_list->size; u++) {
                        if (user_list->data[u].id == p.id) {
                            strcpy(p.nama, user_list->data[u].username);
                            break;
                        }
                    }
                    enqueue(&r->antrian, p);
                }
            }
        }
    }

    fclose(file);
}


void tampilkan_denah(const Denah *denah) {
    printf("\n=== DENAH RUMAH SAKIT (STATIS) ===\n");
    printf("\n");
    printf("    ");
    for (int j = 0; j < denah->kolom; j++) {
        printf("   %d   ", j + 1);
    }
    printf("\n    ");
    for (int j = 0; j < denah->kolom; j++) {
        printf("+-------");
    }
    printf("+\n");

    for (int i = 0; i < denah->baris; i++) {
        printf("%c   ", 'A' + i);
        for (int j = 0; j < denah->kolom; j++) {
            const Ruangan *r = &denah->matrix[i][j];
            printf("| %-5s", r->id);
        }
        printf("|\n    ");
        for (int j = 0; j < denah->kolom; j++) {
            printf("+-------");
        }
        printf("+\n");
    }
}

void tampilkan_detail_ruangan(const Denah *denah, const char *id_ruangan) {
    char id_fixed[10];
    strcpy(id_fixed, id_ruangan);
    trim(id_fixed);

    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            const Ruangan *r = &denah->matrix[i][j];
            if (strcmp(r->id, id_fixed) == 0) {
                printf("\n┌────────────────────────────┐\n");
                printf("│       Ruangan %s\n", r->id);
                printf("├────────────────────────────┤\n");
                printf("│ Kapasitas : %d/%d\n", r->jumlah_pasien, r->kapasitas);
                printf("│ Dokter    : %s\n", r->dokter.id ? r->dokter.nama : "-");
                printf("├────────────────────────────┤\n");

                printf("│ Pasien    :\n");
                if (r->jumlah_pasien == 0) {
                    printf("│   -\n");
                } else {
                    for (int k = 0; k < r->jumlah_pasien; k++) {
                        printf("│   %d. %s (ID: %d)\n", k + 1, r->pasien[k].nama, r->pasien[k].id);
                    }
                }

                printf("├────────────────────────────┤\n");
                printf("│ Antrian   :\n");
                if (isEmptyQueue(r->antrian)) {
                    printf("│   -\n");
                } else {
                    Queue temp = r->antrian;
                    int idx = 1;
                    while (!isEmptyQueue(temp)) {
                        Pasien p;
                        dequeue(&temp, &p);
                        printf("│   %d. %s (ID: %d)\n", idx++, p.nama, p.id);
                    }
                }

                printf("└────────────────────────────┘\n");
                return;
            }
        }
    }
    printf("Ruangan %s tidak ditemukan!\n", id_fixed);
}

void lihat_semua_antrian(const Denah *denah) {
    tampilkan_denah(denah);
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            const Ruangan *r = &denah->matrix[i][j];
            if (r->dokter.id != 0) {
                printf("\n=========== %s ===========\n", r->id);
                printf("Kapasitas : %d\n", r->kapasitas);
                printf("Dokter    : %s\n", r->dokter.nama);

                printf("Pasien di dalam ruangan:\n");
                if (r->jumlah_pasien == 0) {
                    printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
                } else {
                    for (int p = 0; p < r->jumlah_pasien; p++) {
                        printf("  %d. %s (ID: %d)\n", p + 1, r->pasien[p].nama, r->pasien[p].id);
                    }
                }

                printf("Pasien di antrian:\n");
                if (isEmptyQueue(r->antrian)) {
                    printf("  Tidak ada pasien di antrian saat ini.\n");
                } else {
                    Queue temp = r->antrian;
                    int idx = 1;
                    while (!isEmptyQueue(temp)) {
                        Pasien p;
                        dequeue(&temp, &p);
                        printf("  %d. %s (ID: %d)\n", idx++, p.nama, p.id);
                    }
                }
            }
        }
    }
}

void free_denah(Denah *denah) {
}