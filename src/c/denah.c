#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "header/denah.h"
#include "header/utils.h"
#include "header/queue.h"

#define MAX_PASIEN 10

void init_denah(Denah *denah, const char *config_path) {
    FILE *file = fopen(config_path, "r");
    if (!file) {
        perror("Gagal membuka file config");
        return;
    }

    char line[256];

    // Baca baris dan kolom
    if (!fgets(line, sizeof(line), file)) {
        printf("Gagal membaca baris dan kolom dari file config\n");
        fclose(file);
        return;
    }

    int b, k;
    if (sscanf(line, "%d %d", &b, &k) != 2) {
        printf("Format baris dan kolom di config salah. Harus: <baris> <kolom>\n");
        fclose(file);
        return;
    }
    denah->baris = b;
    denah->kolom = k;

    // Baca kapasitas ruangan
    if (!fgets(line, sizeof(line), file)) {
        printf("Gagal membaca kapasitas dari file config\n");
        fclose(file);
        return;
    }

    int kapasitas;
    if (sscanf(line, "%d", &kapasitas) != 1) {
        printf("Format kapasitas di config salah. Harus angka.\n");
        fclose(file);
        return;
    }

    // Inisialisasi tiap ruangan
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            createQueue(&r->antrian);

            // Buat ID ruangan: A1, A2, B1, B2, dst
            snprintf(r->id, sizeof(r->id), "%c%d", 'A' + i, j + 1);
            r->kapasitas = kapasitas;
            r->jumlah_pasien = 0;
            r->is_terisi = false;
            r->dokter.id = 0;
            r->dokter.nama[0] = '\0';

            // Baca data dokter dan pasien dari file config per ruangan (jika ada)
            if (!fgets(line, sizeof(line), file)) {
                // Jika file habis, maka anggap ruangan kosong
                continue;
            }

            // Parsing data dokter dan pasien (format bebas angka dipisah spasi)
            int id_dokter = 0;
            int pasien_count = 0;
            int current_number = 0;
            int is_dokter_parsed = 0;

            for (int idx = 0; line[idx] != '\0'; idx++) {
                if (line[idx] >= '0' && line[idx] <= '9') {
                    current_number = current_number * 10 + (line[idx] - '0');
                } else if (line[idx] == ' ' || line[idx] == '\n') {
                    if (current_number > 0) {
                        if (!is_dokter_parsed) {
                            // Data pertama adalah id dokter
                            id_dokter = current_number;
                            is_dokter_parsed = 1;
                            r->dokter.id = id_dokter;
                            snprintf(r->dokter.nama, sizeof(r->dokter.nama), "Dr. %d", id_dokter);
                            r->is_terisi = true;
                        } else {
                            // Data berikutnya pasien
                            if (pasien_count < kapasitas) {
                                Pasien *p = &r->pasien[pasien_count++];
                                p->id = current_number;
                                snprintf(p->nama, sizeof(p->nama), "Pasien %d", current_number);
                                r->jumlah_pasien++;
                            } else {
                                Pasien pasien_baru;
                                pasien_baru.id = current_number;
                                snprintf(pasien_baru.nama, sizeof(pasien_baru.nama), "Pasien %d", current_number);
                                enqueue(&r->antrian, pasien_baru);
                            }
                        }
                    }
                    current_number = 0;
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