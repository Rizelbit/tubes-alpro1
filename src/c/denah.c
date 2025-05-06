#include "denah.h"
#include <string.h>
#include <stdlib.h>

#define MAX_PASIEN 10  // Maksimal pasien per ruangan

void init_denah(Denah *denah, const char *config_path) {
    FILE *file = fopen(config_path, "r");
    if (!file) {
        perror("Gagal membuka file config");
        return;
    }

    char line[256];

    // Baca baris pertama: baris dan kolom
    if (!fgets(line, sizeof(line), file)) return;
    line[strcspn(line, "\r\n")] = '\0';
    int b = 0, k = 0, idx = 0;
    while (line[idx] && line[idx] == ' ') idx++;
    while (line[idx] >= '0' && line[idx] <= '9') b = b * 10 + (line[idx++] - '0');
    while (line[idx] && (line[idx] < '0' || line[idx] > '9')) idx++;
    while (line[idx] >= '0' && line[idx] <= '9') k = k * 10 + (line[idx++] - '0');

    denah->baris = b;
    denah->kolom = k;

    if (b > MAX_BARIS || k > MAX_KOLOM) {
        printf("Ukuran denah melebihi kapasitas maksimum!\n");
        fclose(file);
        return;
    }

    // Baca baris kedua: kapasitas
    if (!fgets(line, sizeof(line), file)) return;
    int kapasitas = 0, i = 0;
    while (line[i] && line[i] == ' ') i++;
    while (line[i] >= '0' && line[i] <= '9') kapasitas = kapasitas * 10 + (line[i++] - '0');

    // Baca setiap ruangan
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            sprintf(r->id, "%c%d", 'A' + i, j + 1);
            r->kapasitas = kapasitas;
            r->jumlah_pasien = 0;
            r->is_terisi = false;

            // Baca id dokter
            if (!fgets(line, sizeof(line), file)) break;
            int id_dokter = 0;
            int d = 0;
            while (line[d] && line[d] == ' ') d++;
            while (line[d] >= '0' && line[d] <= '9') id_dokter = id_dokter * 10 + (line[d++] - '0');

            if (id_dokter != 0) {
                r->dokter.id = id_dokter;
                sprintf(r->dokter.nama, "Dr. %d", id_dokter);
                r->is_terisi = true;
            }

            // Baca daftar pasien (jika ada)
            if (fgets(line, sizeof(line), file)) {
                line[strcspn(line, "\r\n")] = '\0';

                char *token = strtok(line, " ");
                while (token && r->jumlah_pasien < kapasitas) {
                    int pasien_id = 0;
                    int valid = 1;
                    for (int ti = 0; token[ti]; ti++) {
                        if (token[ti] < '0' || token[ti] > '9') {
                            valid = 0;
                            break;
                        }
                        pasien_id = pasien_id * 10 + (token[ti] - '0');
                    }

                    if (!valid || pasien_id <= 0) break;

                    r->pasien[r->jumlah_pasien].id = pasien_id;
                    sprintf(r->pasien[r->jumlah_pasien].nama, "Pasien %d", pasien_id);
                    r->jumlah_pasien++;
                    r->is_terisi = true;

                    token = strtok(NULL, " ");
                }
            }
        }
    }

    fclose(file);
}

void tampilkan_denah(const Denah *denah) {
    printf("\n=== DENAH RUMAH SAKIT (STATIS) ===\n");

    // Header kolom
    printf("    ");
    for (int j = 0; j < denah->kolom; j++) {
        printf("  %-4d", j + 1);
    }
    printf("\n");

    // Garis pembatas
    printf("    +");
    for (int j = 0; j < denah->kolom; j++) {
        printf("------+");
    }
    printf("\n");

    // Isi denah
    for (int i = 0; i < denah->baris; i++) {
        printf("%c   |", 'A' + i);
        for (int j = 0; j < denah->kolom; j++) {
            const Ruangan *r = &denah->matrix[i][j];
            char status = r->is_terisi ? (r->dokter.id ? 'D' : 'P') : '_';
            printf(" %c%-3s |", status, r->id);
        }
        printf("\n");

        // Garis pembatas
        printf("    +");
        for (int j = 0; j < denah->kolom; j++) {
            printf("------+");
        }
        printf("\n");
    }
}

void tampilkan_detail_ruangan(const Denah *denah, const char *id_ruangan) {
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            const Ruangan *r = &denah->matrix[i][j];
            if (strcmp(r->id, id_ruangan) == 0) {
                printf("\n--- Detail Ruangan %s ---\n", r->id);
                printf("Kapasitas : %d/%d\n", r->jumlah_pasien, r->kapasitas);
                printf("Dokter    : %s\n", r->dokter.id ? r->dokter.nama : "-");

                printf("Pasien    : ");
                if (r->jumlah_pasien == 0) {
                    printf("-\n");
                } else {
                    printf("\n");
                    for (int k = 0; k < r->jumlah_pasien; k++) {
                        printf("  %d. %s (ID: %d)\n", k+1, r->pasien[k].nama, r->pasien[k].id);
                    }
                }
                return;
            }
        }
    }
    printf("Ruangan %s tidak ditemukan!\n", id_ruangan);
}

void free_denah(Denah *denah) {
}
