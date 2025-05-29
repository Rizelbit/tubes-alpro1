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
        denah->baris = 2;
        denah->kolom = 3;
        KAPASITAS_RUANGAN = 3;
        KAPASITAS_ANTRIAN = 4;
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

    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            Ruangan *r = &denah->matrix[i][j];
            while (r->jumlah_pasien < r->kapasitas && !isEmptyLL(&r->antrian)) {
                PasienNode p;
                dequeue(&r->antrian, &p);
                r->pasien[r->jumlah_pasien++] = p;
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

void ubah_denah(Denah *denah_param, UserList *user_list, int new_baris, int new_kolom) {
    printf("\n=== UBAH DENAH ===\n");

    if (new_baris <= 0 || new_kolom <= 0 || new_baris > MAX_BARIS || new_kolom > MAX_KOLOM) {
        printf("Ukuran denah tidak valid (baris dan kolom harus > 0 dan <= %d).\n", MAX_BARIS);
        return;
    }

    for (int i = 0; i < denah_param->baris; i++) {
        for (int j = 0; j < denah_param->kolom; j++) {
            Ruangan *r = &denah_param->matrix[i][j];
            if ((i >= new_baris || j >= new_kolom)) {
                if (r->is_terisi) {
                    printf("Tidak dapat mengubah ukuran denah. Ruangan %s masih ditempati oleh Dokter %s.\n", r->id, r->dokter.nama);
                    printf("Silakan pindahkan dokter terlebih dahulu.\n");
                    return;
                }
                if (r->jumlah_pasien > 0) {
                    printf("Tidak dapat mengubah ukuran denah. Ruangan %s masih memiliki pasien dalam perawatan.\n", r->id);
                    printf("Silakan kosongkan ruangan terlebih dahulu.\n");
                    return;
                }
                if (!isEmptyLL(&r->antrian)) {
                    printf("Tidak dapat mengubah ukuran denah. Ruangan %s masih memiliki pasien dalam antrian.\n", r->id);
                    printf("Silakan kosongkan antrian terlebih dahulu.\n");
                    return;
                }
            }
        }
    }

    for (int i = 0; i < denah_param->baris; i++) {
        for (int j = 0; j < denah_param->kolom; j++) {
            if (i >= new_baris || j >= new_kolom) {
                freeQueueLL(&denah_param->matrix[i][j].antrian);

                denah_param->matrix[i][j].is_terisi = false;
                denah_param->matrix[i][j].dokter.id = 0;
                denah_param->matrix[i][j].dokter.nama[0] = '\0';
                denah_param->matrix[i][j].jumlah_pasien = 0;
            }
        }
    }

    denah_param->baris = new_baris;
    denah_param->kolom = new_kolom;

    for (int i = 0; i < denah_param->baris; i++) {
        for (int j = 0; j < denah_param->kolom; j++) {
            Ruangan *r = &denah_param->matrix[i][j];
            char expected_id[10];
            sprintf(expected_id, "%c%d", 'A' + i, j + 1);

            if (strcmp(r->id, expected_id) != 0 ||
                r->dokter.id == 0) {
                
                sprintf(r->id, "%c%d", 'A' + i, j + 1);
                r->is_terisi = false;
                r->dokter.id = 0;
                r->dokter.nama[0] = '\0';
                r->jumlah_pasien = 0;
                r->kapasitas = KAPASITAS_RUANGAN;
                initQueueLL(&r->antrian);
            }
        }
    }
    printf("Denah rumah sakit berhasil diubah menjadi %d baris dan %d kolom.\n", new_baris, new_kolom);
}

void pindah_dokter(Denah *denah_param, UserList *user_list, const char *ruangan_asal_id, const char *ruangan_tujuan_id) {
    printf("\n=== PINDAH DOKTER ===\n");

    Ruangan *ruangan_asal = NULL;
    Ruangan *ruangan_tujuan = NULL;

    for (int i = 0; i < denah_param->baris; i++) {
        for (int j = 0; j < denah_param->kolom; j++) {
            Ruangan *r = &denah_param->matrix[i][j];
            if (strcasecmp(r->id, ruangan_asal_id) == 0) {
                ruangan_asal = r;
            }
            if (strcasecmp(r->id, ruangan_tujuan_id) == 0) {
                ruangan_tujuan = r;
            }
        }
    }

    if (!ruangan_asal) {
        printf("Ruangan %s tidak ditemukan!\n", ruangan_asal_id);
        return;
    }
    if (!ruangan_tujuan) {
        printf("Ruangan %s tidak ditemukan!\n", ruangan_tujuan_id);
        return;
    }

    if (!ruangan_asal->is_terisi) {
        printf("Pemindahan gagal. Ruangan %s Kosong.\n", ruangan_asal->id);
        return;
    }

    if (ruangan_tujuan->is_terisi) {
        printf("Pemindahan gagal. Ruangan %s Sudah ditempati oleh Dokter %s!\n", ruangan_tujuan->id, ruangan_tujuan->dokter.nama);
        return;
    }

    ruangan_tujuan->dokter = ruangan_asal->dokter;
    ruangan_tujuan->is_terisi = true;

    for (int k = 0; k < ruangan_asal->jumlah_pasien; k++) {
        if (ruangan_tujuan->jumlah_pasien < ruangan_tujuan->kapasitas) {
            ruangan_tujuan->pasien[ruangan_tujuan->jumlah_pasien++] = ruangan_asal->pasien[k];
        } else {
            enqueueLL(&ruangan_tujuan->antrian, ruangan_asal->pasien[k].pasien);
        }
    }
    ruangan_asal->jumlah_pasien = 0;

    while (!isEmptyLL(&ruangan_asal->antrian)) {
        PasienNode temp_node;
        dequeue(&ruangan_asal->antrian, &temp_node);
        enqueueLL(&ruangan_tujuan->antrian, temp_node.pasien);
    }

    ruangan_asal->dokter.id = 0;
    ruangan_asal->dokter.nama[0] = '\0';
    ruangan_asal->is_terisi = false;

    printf("\nDokter %s berhasil dipindahkan dari ruangan %s ke ruangan %s!\n", ruangan_tujuan->dokter.nama, ruangan_asal->id, ruangan_tujuan->id);
}