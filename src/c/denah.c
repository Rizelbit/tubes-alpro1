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
    int index = 0;

    // Baca ukuran denah (2x3)
    if (!fgets(line, sizeof(line), file)) return;
    int b = 0, k = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] >= '0' && line[i] <= '9') {
            if (b == 0) {
                b = b * 10 + (line[i] - '0');
            } else {
                k = k * 10 + (line[i] - '0');
            }
        }
    }
    denah->baris = b;
    denah->kolom = k;

    // Baca kapasitas pasien per ruangan (3)
    if (!fgets(line, sizeof(line), file)) return;
    int kapasitas = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] >= '0' && line[i] <= '9') {
            kapasitas = kapasitas * 10 + (line[i] - '0');
        }
    }

    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            snprintf(r->id, sizeof(r->id), "%c%d", 'A' + i, j + 1);
            r->kapasitas = kapasitas;
            r->jumlah_pasien = 0;
            r->jumlah_antrian = 0;
            r->is_terisi = false;

            // Baca dokter dan pasien
            if (!fgets(line, sizeof(line), file)) break;

            int id_dokter = 0;
            int pasien_count = 0;
            int current_number = 0;
            int is_dokter_parsed = 0;

            for (int i = 0; line[i] != '\0'; i++) {
                if (line[i] >= '0' && line[i] <= '9') {
                    current_number = current_number * 10 + (line[i] - '0');
                } else if (line[i] == ' ' || line[i] == '\n') {
                    if (current_number > 0) {
                        if (!is_dokter_parsed) {
                            id_dokter = current_number;
                            is_dokter_parsed = 1;
                            r->dokter.id = id_dokter;
                            snprintf(r->dokter.nama, sizeof(r->dokter.nama), "Dr. %d", id_dokter);
                            r->is_terisi = true;
                        } else if (pasien_count < kapasitas) {
                            Pasien *p = &r->pasien[pasien_count++];
                            p->id = current_number;
                            snprintf(p->nama, sizeof(p->nama), "Pasien %d", current_number);
                            r->jumlah_pasien++;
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
            printf("| %c%-4s", status, r->id);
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