#include <string.h>
#include <stdlib.h>
#include "..\header\denah.h"

#define MAX_PASIEN 10

void init_denah(Denah *denah, const char *config_path) {
    FILE *file = fopen(config_path, "r");
    if (!file) {
        perror("Gagal membuka file config");
        return;
    }

    char line[256];

    if (!fgets(line, sizeof(line), file)) return;
    int b = 0, k = 0, idx = 0;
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

    if (!fgets(line, sizeof(line), file)) return;
    int kapasitas = atoi(line);

    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            sprintf(r->id, "%c%d", 'A' + i, j + 1);
            r->kapasitas = kapasitas;
            r->jumlah_pasien = 0;
            r->jumlah_antrian = 0;
            r->is_terisi = false;

            if (!fgets(line, sizeof(line), file)) break;
            int id_dokter = atoi(line);
            if (id_dokter != 0) {
                r->dokter.id = id_dokter;
                sprintf(r->dokter.nama, "Dr. %d", id_dokter);
                r->is_terisi = true;
            }

            if (fgets(line, sizeof(line), file)) {
                char *token = strtok(line, " ");
                while (token && r->jumlah_pasien < kapasitas) {
                    int id = atoi(token);
                    if (id > 0) {
                        Pasien *p = &r->pasien[r->jumlah_pasien++];
                        p->id = id;
                        sprintf(p->nama, "Pasien %d", id);
                        r->is_terisi = true;
                    }
                    token = strtok(NULL, " ");
                }
            }

            if (fgets(line, sizeof(line), file)) {
                char *token = strtok(line, " ");
                while (token && r->jumlah_antrian < MAX_PASIEN) {
                    int id = atoi(token);
                    if (id > 0) {
                        Pasien *p = &r->antrian[r->jumlah_antrian++];
                        p->id = id;
                        sprintf(p->nama, "Pasien %d", id);
                    }
                    token = strtok(NULL, " ");
                }
            }
        }
    }

    fclose(file);
}

void tampilkan_denah(const Denah *denah) {
    printf("\n=== DENAH RUMAH SAKIT (STATIS) ===\n");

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
            char status = r->is_terisi ? (r->dokter.id ? 'D' : 'P') : '_';
            printf("| %c %-3s", status, r->id);
        }
        printf("|\n    ");
        for (int j = 0; j < denah->kolom; j++) {
            printf("+-------");
        }
        printf("+\n");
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
                        printf("  %d. %s (ID: %d)\n", k + 1, r->pasien[k].nama, r->pasien[k].id);
                    }
                }

                printf("Antrian   : ");
                if (r->jumlah_antrian == 0) {
                    printf("-\n");
                } else {
                    printf("\n");
                    for (int k = 0; k < r->jumlah_antrian; k++) {
                        printf("  %d. %s (ID: %d)\n", k + 1, r->antrian[k].nama, r->antrian[k].id);
                    }
                }
                return;
            }
        }
    }
    printf("Ruangan %s tidak ditemukan!\n", id_ruangan);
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
                if (r->jumlah_antrian == 0) {
                    printf("  Tidak ada pasien di antrian saat ini.\n");
                } else {
                    for (int q = 0; q < r->jumlah_antrian; q++) {
                        printf("  %d. %s (ID: %d)\n", q + 1, r->antrian[q].nama, r->antrian[q].id);
                    }
                }
            }
        }
    }
}

void free_denah(Denah *denah) {
}