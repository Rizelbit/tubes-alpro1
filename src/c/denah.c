#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "header/denah.h"
#include "header/utils.h"
#include "header/queueLL.h"

#define MAX_PASIEN 10

int KAPASITAS_RUANGAN = 0;
int KAPASITAS_ANTRIAN = 0;

void save_config(const char *filename, Denah *denah) {
    FILE *fp = fopen(filename, "w");
    if (!fp) return;

    fprintf(fp, "%d %d\n", denah->baris, denah->kolom);
    fprintf(fp, "%d %d\n", KAPASITAS_RUANGAN, KAPASITAS_ANTRIAN);

    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            if (!r->is_terisi) {
                fprintf(fp, "0\n");
                continue;
            }
            fprintf(fp, "%d", r->dokter.id);
            for (int k = 0; k < r->jumlah_pasien; k++) {
                fprintf(fp, " %d", r->pasien[k].pasien.id);
            }
            PasienNode *curr = r->antrian.head;
            while (curr) {
                fprintf(fp, " %d", curr->pasien.id);
                curr = curr->next;
            }
            fprintf(fp, "\n");
        }
    }
    fclose(fp);
}

void load_config(const char *filename, Denah *denah, UserList *users) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Gagal membuka file konfigurasi %s\n", filename);
        return;
    }

    char line[256];

    if (!fgets(line, sizeof(line), fp)) {
        fclose(fp);
        printf("Format file konfigurasi tidak valid\n");
        return;
    }

    char *ptr = line;
    denah->baris = atoi(ptr);
    while (*ptr && !isspace(*ptr)) ptr++;
    while (*ptr && isspace(*ptr)) ptr++;
    denah->kolom = atoi(ptr);

    if (!fgets(line, sizeof(line), fp)) {
        fclose(fp);
        printf("Format kapasitas tidak valid\n");
        return;
    }
    
    ptr = line;
    KAPASITAS_RUANGAN = atoi(ptr);
    while (*ptr && !isspace(*ptr)) ptr++;
    while (*ptr && isspace(*ptr)) ptr++;
    KAPASITAS_ANTRIAN = atoi(ptr);

    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];

            sprintf(r->id, "%c%d", 'A' + i, j + 1);
            
            r->is_terisi = false;
            r->dokter.id = 0;
            r->dokter.nama[0] = '\0';
            r->jumlah_pasien = 0;
            r->kapasitas = KAPASITAS_RUANGAN;
            initQueueLL(&r->antrian);
        }
    }

    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            if (!fgets(line, sizeof(line), fp)) {
                fclose(fp);
                printf("Data ruangan tidak lengkap\n");
                return;
            }

            Ruangan *r = &denah->matrix[i][j];
            ptr = line;

            int dokter_id = atoi(ptr);
            if (dokter_id != 0) {
                User *dokter = get_user_by_id(users, dokter_id);
                if (dokter && strcmp(dokter->role, "Dokter") == 0) {
                    r->is_terisi = true;
                    r->dokter.id = dokter->id;
                    snprintf(r->dokter.nama, sizeof(r->dokter.nama), "Dr. %.95s", dokter->username);
                }
            }

            while (*ptr && !isspace(*ptr)) ptr++;
            while (*ptr && isspace(*ptr)) ptr++;
            
            while (*ptr && *ptr != '\n') {
                int pasien_id = atoi(ptr);
                if (pasien_id == 0) break;
                
                User *pasien = get_user_by_id(users, pasien_id);
                if (pasien && strcmp(pasien->role, "Pasien") == 0) {
                    if (r->is_terisi && r->jumlah_pasien < r->kapasitas) {
                        r->pasien[r->jumlah_pasien].pasien = *pasien;
                        r->jumlah_pasien++;
                    } else {
                        enqueueLL(&r->antrian, *pasien);
                    }
                }
                
                while (*ptr && !isspace(*ptr)) ptr++;
                while (*ptr && isspace(*ptr)) ptr++;
            }
        }
    }
    fclose(fp);
}

void tampilkan_denah(const Denah *denah) {
    printf("\n=== DENAH RUMAH SAKIT ===\n\n");

    printf("     ");
    for (int j = 0; j < denah->kolom; j++) {
        printf("   %-3d  ", j+1);
    }
    printf("\n");

    printf("     +");
    for (int j = 0; j < denah->kolom; j++) {
        printf("-------+");
    }
    printf("\n");
    
    for (int i = 0; i < denah->baris; i++) {
        printf("  %c  |", 'A' + i);

        for (int j = 0; j < denah->kolom; j++) {
            const Ruangan *r = &denah->matrix[i][j];
            printf(" %-5s |", r->id);
        }
        printf("\n");

        printf("     |");
        for (int j = 0; j < denah->kolom; j++) {
            const Ruangan *r = &denah->matrix[i][j];
            if (r->is_terisi) {
                char dokter_pendek[6];
                strncpy(dokter_pendek, r->dokter.nama, 5);
                dokter_pendek[5] = '\0';
                printf(" %-5s |", dokter_pendek);
            } else {
                printf(" %-5s |", "---");
            }
        }
        printf("\n");

        printf("     +");
        for (int j = 0; j < denah->kolom; j++) {
            printf("-------+");
        }
        printf("\n");
    }
}

void tampilkan_detail_ruangan(const Denah *denah, const char *id_ruangan) {
    const Ruangan *r = NULL;
    for (int i = 0; i < denah->baris && !r; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            if (strcasecmp(denah->matrix[i][j].id, id_ruangan) == 0) {
                r = &denah->matrix[i][j];
                break;
            }
        }
    }

    if (!r) {
        printf("\nRuangan %s tidak ditemukan!\n", id_ruangan);
        return;
    }

    printf("\n┌───────────────────────────────────┐\n");
    printf("│          RUANGAN %-5s            │\n", r->id);
    printf("├───────────────────────────────────┤\n");
    printf("│ Kapasitas : %2d/%2d                 │\n", r->jumlah_pasien, r->kapasitas);
    printf("│ Dokter    : %-20s  │\n", r->is_terisi ? r->dokter.nama : "-");
    printf("├───────────────────────────────────┤\n");

    printf("│ Pasien dalam ruangan:             │\n");
    if (r->jumlah_pasien == 0) {
        printf("│ - Tidak ada pasien                │\n");
    } else {
        for (int k = 0; k < r->jumlah_pasien; k++) {
            printf("│ %2d. %-19s (ID: %-3d) │\n", 
                  k+1, r->pasien[k].pasien.username, r->pasien[k].pasien.id);
        }
    }

    printf("├───────────────────────────────────┤\n");
    printf("│ Antrian:                          │\n");
    if (isEmptyLL(&r->antrian)) {
        printf("│ - Tidak ada antrian               │\n");
    } else {
        const PasienNode *curr = r->antrian.head;
        int idx = 1;
        while (curr) {
            printf("│ %2d. %-19s (ID: %-3d) │\n", 
                  idx++, curr->pasien.username, curr->pasien.id);
            curr = curr->next;
        }
    }
    printf("└───────────────────────────────────┘\n");
}

void lihat_semua_antrian(const Denah *denah) {
    printf("\n=== DAFTAR ANTRIAN PASIEN ===\n\n");
    int total_pasien = 0;
    int total_antrian = 0;
    bool ada_ruangan_terisi = false;

    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            const Ruangan *r = &denah->matrix[i][j];
            
            if (!r->is_terisi) continue;
            ada_ruangan_terisi = true;

            printf("┌─────────── %s ──────────────┐\n", r->id);
            printf("│ Dokter: %-19s │\n", r->dokter.nama);
            printf("├─────────────────────────────┤\n");

            printf("│ Pasien dalam perawatan:     │\n");
            if (r->jumlah_pasien == 0) {
                printf("│ - Tidak ada pasien          │\n");
            } else {
                for (int k = 0; k < r->jumlah_pasien; k++) {
                    printf("│ %2d. %-13s (ID: %-3d) │\n",
                          k+1, r->pasien[k].pasien.username, r->pasien[k].pasien.id);
                }
                total_pasien += r->jumlah_pasien;
            }

            printf("├─────────────────────────────┤\n");
            printf("│ Antrian:                    │\n");
            if (isEmptyLL(&r->antrian)) {
                printf("│ - Tidak ada antrian         │\n");
            } else {
                PasienNode *curr = r->antrian.head;
                int idx = 1;
                while (curr) {
                    printf("│ %2d. %-13s (ID: %-3d) │\n",
                          idx++, curr->pasien.username, curr->pasien.id);
                    curr = curr->next;
                    total_antrian++;
                }
            }
            printf("└─────────────────────────────┘\n\n");
        }
    }

    if (!ada_ruangan_terisi) {
        printf("Tidak ada ruangan yang terisi dokter\n");
    } else {
        printf("Total pasien dalam perawatan: %d\n", total_pasien);
        printf("Total pasien dalam antrian  : %d\n", total_antrian);
    }
}

void free_denah(Denah *denah) {
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            freeQueueLL(&denah->matrix[i][j].antrian);
        }
    }
}