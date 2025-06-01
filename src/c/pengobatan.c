#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/pengobatan.h"
#include "header/utils.h"
#include "header/user.h"
#include "header/diagnosis.h"
#include "header/denah.h"
#include "header/ui.h"

typedef struct ObatMapEntry {
    int obat_id;
    char nama_obat[MAX_NAMA];
    struct ObatMapEntry *next;
} ObatMapEntry;

typedef struct {
    ObatMapEntry *head;
} ObatMap;

static void init_obat_map(ObatMap *map) {
    map->head = NULL;
}

static void add_obat_map(ObatMap *map, int obat_id, const char *nama_obat) {
    ObatMapEntry *new_entry = malloc(sizeof(ObatMapEntry));
    if (!new_entry) return;
    new_entry->obat_id = obat_id;
    strncpy(new_entry->nama_obat, nama_obat, MAX_NAMA - 1);
    new_entry->nama_obat[MAX_NAMA - 1] = '\0';
    new_entry->next = map->head;
    map->head = new_entry;
}

static const char* get_nama_obat(ObatMap *map, int obat_id) {
    ObatMapEntry *curr = map->head;
    while (curr) {
        if (curr->obat_id == obat_id) return curr->nama_obat;
        curr = curr->next;
    }
    return NULL;
}

static void free_obat_map(ObatMap *map) {
    ObatMapEntry *curr = map->head;
    while (curr) {
        ObatMapEntry *tmp = curr;
        curr = curr->next;
        free(tmp);
    }
    map->head = NULL;
}

void init_map_penyakit(MapPenyakit *map) {
    map->head = NULL;
    map->size = 0;
}

MapPenyakitEntry* add_penyakit(MapPenyakit *map, int penyakit_id, const char *nama_penyakit) {
    MapPenyakitEntry *new_node = malloc(sizeof(MapPenyakitEntry));
    if (!new_node) return NULL;
    new_node->penyakit_id = penyakit_id;
    strncpy(new_node->nama_penyakit, nama_penyakit, MAX_NAMA - 1);
    new_node->nama_penyakit[MAX_NAMA - 1] = '\0';
    new_node->obat_list.head = NULL;
    new_node->obat_list.size = 0;
    new_node->next = map->head;
    map->head = new_node;
    map->size++;
    return new_node;
}

MapPenyakitEntry* find_penyakit_by_id(MapPenyakit *map, int penyakit_id) {
    MapPenyakitEntry *curr = map->head;
    while (curr) {
        if (curr->penyakit_id == penyakit_id) return curr;
        curr = curr->next;
    }
    return NULL;
}

void add_obat_ke_penyakit(MapPenyakitEntry *penyakit, int obat_id, const char *nama_obat) {
    ObatNode *new_obat = malloc(sizeof(ObatNode));
    if (!new_obat) return;
    new_obat->obat_id = obat_id;
    strncpy(new_obat->nama_obat, nama_obat, MAX_NAMA - 1);
    new_obat->nama_obat[MAX_NAMA - 1] = '\0';
    new_obat->next = NULL;

    ObatNode **pp = &penyakit->obat_list.head;
    while (*pp) pp = &((*pp)->next);
    *pp = new_obat;
    penyakit->obat_list.size++;
}

void free_map_penyakit(MapPenyakit *map) {
    MapPenyakitEntry *curr = map->head;
    while (curr) {
        ObatNode *curr_obat = curr->obat_list.head;
        while (curr_obat) {
            ObatNode *tmp = curr_obat;
            curr_obat = curr_obat->next;
            free(tmp);
        }
        MapPenyakitEntry *tmp = curr;
        curr = curr->next;
        free(tmp);
    }
    map->head = NULL;
    map->size = 0;
}

// Load data pengobatan dari CSV
void load_data_pengobatan(const char *penyakit_csv, const char *obat_csv, const char *obat_penyakit_csv, MapPenyakit *map) {
    ObatMap obat_map;
    init_obat_map(&obat_map);

    char line[256];
    char field[3][MAX_NAMA];

    // Load obat.csv
    FILE *fobat = fopen(obat_csv, "r");
    if (!fobat) {
        printMerah("[!] Gagak buka file "); printKuningBold(obat_csv); printf(".\n");
        return;
    }

    fgets(line, sizeof(line), fobat);
    while (fgets(line, sizeof(line), fobat)) {
        int i = 0, col = 0, j = 0;
        while (line[i] != '\0' && line[i] != '\n') {
            if (line[i] == ',') {
                field[col][j] = '\0';
                col++; j = 0;
            } else {
                field[col][j++] = line[i];
            }
            i++;
        }
        field[col][j] = '\0';

        int id = atoi(field[0]);
        strip_newline(field[1]);
        add_obat_map(&obat_map, id, field[1]);
    }
    fclose(fobat);

    // Load penyakit.csv
    FILE *fpenyakit = fopen(penyakit_csv, "r");
    if (!fpenyakit) {
        printMerah("[!] Gagal buka file "); printKuningBold(penyakit_csv); printf(".\n");
        free_obat_map(&obat_map);
        return;
    }

    fgets(line, sizeof(line), fpenyakit); 
    while (fgets(line, sizeof(line), fpenyakit)) {
        int i = 0, col = 0, j = 0;
        while (line[i] != '\0' && line[i] != '\n') {
            if (line[i] == ',') {
                field[col][j] = '\0';
                col++; j = 0;
            } else {
                field[col][j++] = line[i];
            }
            i++;
        }
        field[col][j] = '\0';

        int id = atoi(field[0]);
        add_penyakit(map, id, field[1]);
    }
    fclose(fpenyakit);

    // Load obat_penyakit.csv
    FILE *fop = fopen(obat_penyakit_csv, "r");
    if (!fop) {
        printMerah("[!] Gagal buka file "); printKuningBold(obat_penyakit_csv); printMerah(".\n");
        free_obat_map(&obat_map);
        free_map_penyakit(map);
        return;
    }

    fgets(line, sizeof(line), fop); 
    while (fgets(line, sizeof(line), fop)) {
        int i = 0, col = 0, j = 0;
        while (line[i] != '\0' && line[i] != '\n') {
            if (line[i] == ',') {
                field[col][j] = '\0';
                col++; j = 0;
            } else {
                field[col][j++] = line[i];
            }
            i++;
        }
        field[col][j] = '\0';

        int obat_id = atoi(field[0]);
        int penyakit_id = atoi(field[1]);

        MapPenyakitEntry *penyakit = find_penyakit_by_id(map, penyakit_id);
        if (penyakit) {
            const char *nama_obat = get_nama_obat(&obat_map, obat_id);
            if (nama_obat) {
                add_obat_ke_penyakit(penyakit, obat_id, nama_obat);
            }
        }
    }
    fclose(fop);

    free_obat_map(&obat_map);
}

static int validasi_urutan_obat(DiagnosaPasien *dp) {
    if (dp->jumlah_diminu != dp->jumlah_resep) {
        return 0;
    }

    for (int i = 0; i < dp->jumlah_resep; i++) {
        if (!check_case(dp->resep_obat[i], dp->obat_diminu[i])) {
            return 0;
        }
    }
    return 1;
}

void fitur_pulangdok(User *pasien_login, DiagnosaList *diag_list, UserList *user_list, Denah *denah_param) {
    printBold("\nSedang dilakukan pengecekan oleh dokter...\n\n");

    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, pasien_login->id);

    if (!dp) {
        printMerah("[!] Riwayat diagnosis tidak ditemukan.\n");
        return;
    }

    if (strlen(dp->penyakit_terdiagnosis) == 0) {
        printMerah("[!] Kamu belum menerima diagnosis dari dokter. Harap tunggu pemeriksaan!\n");
        return;
    }

    if (dp->jumlah_resep == 0) {
        printMerah("[!] Dokter belum memberikan resep obat.\n");
        return;
    }

    if (dp->jumlah_diminu == 0) {
        printMerah("[!] Kamu belum meminum obat apa pun. Minumlah dulu sesuai resep dokter!\n");
        return;
    }

    // Jika belum semua obat diminum
    if (dp->jumlah_diminu < dp->jumlah_resep) {
        printMerah("[!] Masih ada obat yang belum kamu habiskan.\n");

        printBold("\n📋 STATUS OBAT PASIEN\n");

        // Belum diminum
        printBold("Obat yang belum diminum:\n");
        int count_belum = 0;
        for (int i = 0; i < dp->jumlah_resep; i++) {
            bool sudah_diminum = false;
            for (int j = 0; j < dp->jumlah_diminu; j++) {
                if (check_case(dp->resep_obat[i], dp->obat_diminu[j])) {
                    sudah_diminum = true;
                    break;
                }
            }
            if (!sudah_diminum) {
                printf("  %d. ", ++count_belum);
                printKuningBold(dp->resep_obat[i]); printf("\n");
            }
        }

        if (count_belum == 0) {
            printBold("- Tidak ada, semua obat sudah diminum.\n");
        }

        // Sudah diminum
        printBold("\nObat yang sudah diminum (");
        printf("%d/%d", dp->jumlah_diminu, dp->jumlah_resep);
        printBold("):\n");

        if (dp->jumlah_diminu == 0) {
            printBold("- Belum ada obat yang diminum.\n");
        } else {
            for (int i = 0; i < dp->jumlah_diminu; i++) {
                printf("  - "); printKuningBold(dp->obat_diminu[i]); printf("\n");
            }
        }

        return;
    }

    // Urutan tidak sesuai
    if (!validasi_urutan_obat(dp)) {
        printMerah("[!] Urutan konsumsi obat tidak sesuai dengan resep dokter!\n");

        printBold("\nUrutan yang seharusnya:\n");
        for (int i = 0; i < dp->jumlah_resep; i++) {
            if (i > 0) printf(" -> ");
            printKuningBold(dp->resep_obat[i]);
        }

        printBold("\n\nUrutan yang kamu minum:\n");
        for (int i = 0; i < dp->jumlah_diminu; i++) {
            if (i > 0) printf(" -> ");
            printKuningBold(dp->obat_diminu[i]);
        }

        printBold("\n\nSilakan minta bantuan dokter untuk penawar agar bisa memulai ulang urutan peminuman obat.\n");
        return;
    }

    // Semua valid, pasien sembuh
    printBold("🎉 Selamat! Kamu telah dinyatakan "); printKuningBold("sembuh total"); printBold(" oleh dokter!\n");
    printBold("Silakan pulang dan jaga kesehatan selalu 🙏\n");

    // Update riwayat
    strcpy(pasien_login->riwayat_penyakit, dp->penyakit_terdiagnosis);
    dp->penyakit_terdiagnosis[0] = '\0';
    dp->jumlah_resep = 0;
    dp->jumlah_diminu = 0;
    for (int i = 0; i < MAX_OBAT_PER_PASIEN; i++) {
        dp->resep_obat[i][0] = '\0';
        dp->obat_diminu[i][0] = '\0';
    }

    // dequeue dari ruangan/antrian
    Ruangan *ruangan_pasien = NULL;
    for (int i = 0; i < denah_param->baris && !ruangan_pasien; i++) {
        for (int j = 0; j < denah_param->kolom && !ruangan_pasien; j++) {
            Ruangan *r = &denah_param->matrix[i][j];

            // Cari di ruangan
            for (int k = 0; k < r->jumlah_pasien; k++) {
                if (r->pasien[k].pasien.id == pasien_login->id) {
                    for (int l = k; l < r->jumlah_pasien - 1; l++) {
                        r->pasien[l] = r->pasien[l + 1];
                    }
                    memset(&r->pasien[r->jumlah_pasien - 1], 0, sizeof(PasienNode));
                    r->jumlah_pasien--;
                    ruangan_pasien = r;
                    break;
                }
            }

            // Cari di antrian
            if (!ruangan_pasien) {
                PasienNode *curr = r->antrian.head, *prev = NULL;
                while (curr) {
                    if (curr->pasien.id == pasien_login->id) {
                        if (prev) {
                            prev->next = curr->next;
                            if (curr == r->antrian.tail) r->antrian.tail = prev;
                        } else {
                            r->antrian.head = curr->next;
                            if (!r->antrian.head) r->antrian.tail = NULL;
                        }
                        free(curr);
                        r->antrian.length--;
                        ruangan_pasien = r;
                        break;
                    }
                    prev = curr;
                    curr = curr->next;
                }
            }
        }
    }
    if (ruangan_pasien) {
        User *dokter = get_user_by_id(user_list, ruangan_pasien->dokter.id);
        if (dokter) {
            dokter->aura++;
        }
    }

    // enter pasien antrian ke ruangan
    if (ruangan_pasien && !isEmptyLL(&ruangan_pasien->antrian) && ruangan_pasien->jumlah_pasien < ruangan_pasien->kapasitas) {
        PasienNode next;
        dequeue(&ruangan_pasien->antrian, &next);
        ruangan_pasien->pasien[ruangan_pasien->jumlah_pasien++] = next;

        printBold("\nPasien "); printKuningBold(next.pasien.username);
        printBold(" kini memasuki ruangan "); printKuningBold(ruangan_pasien->id); printBold(".\n");
    }
}


MapPenyakitEntry* cari_penyakit_berdasar_nama(MapPenyakit *map, const char *nama_penyakit) {
    MapPenyakitEntry *curr = map->head;
    while (curr) {
        if (strcasecmp(curr->nama_penyakit, nama_penyakit) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void fitur_ngobatin_dokter(User *dokter_login, Denah *denah, UserList *user_list, DiagnosaList *diag_list, MapPenyakit *map) {
    Ruangan *ruang = cari_ruangan_dokter(denah, dokter_login->id);
    if (!ruang) {
        printMerah("\n[!] Dokter belum ditugaskan ke ruangan mana pun!\n");
        return;
    }

    if (ruang->jumlah_pasien == 0) {
        printMerah("\n[!] Tidak ada pasien di ruangan untuk diobati!\n");
        return;
    }

    PasienNode *p = &ruang->pasien[0];
    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, p->pasien.id);

    if (!dp || strlen(dp->penyakit_terdiagnosis) == 0) {
        printMerah("\n[!] Pasien belum terdiagnosis penyakit apapun!\n");
        return;
    }

    MapPenyakitEntry *penyakit_map = cari_penyakit_berdasar_nama(map, dp->penyakit_terdiagnosis);
    if (!penyakit_map || penyakit_map->obat_list.head == NULL) {
        printMerah("\n[!] Tidak ditemukan obat untuk penyakit ");
        printKuningBold(dp->penyakit_terdiagnosis);
        printf("!\n");
        return;
    }

    dp->jumlah_resep = 0;
    ObatNode *o = penyakit_map->obat_list.head;

    while (o && dp->jumlah_resep < MAX_OBAT_PER_PASIEN) {
        // Normalisasi dan salin ke resep
        char clean_nama_obat[MAX_FIELD_LENGTH];
        strncpy(clean_nama_obat, o->nama_obat, MAX_FIELD_LENGTH - 1);
        clean_nama_obat[MAX_FIELD_LENGTH - 1] = '\0';
        strip_newline(clean_nama_obat);
        trim(clean_nama_obat);

        strncpy(dp->resep_obat[dp->jumlah_resep], clean_nama_obat, MAX_FIELD_LENGTH - 1);
        dp->resep_obat[dp->jumlah_resep][MAX_FIELD_LENGTH - 1] = '\0';
        dp->jumlah_resep++;

        o = o->next;
    }

    printBold("\n💊 PRESCRIPTION CARD\n");
    printBold("───────────────────────────────────────\n");
    printBold("👤 Nama     : "); printKuningBold(p->pasien.username); printf("\n");
    printBold("🆔 ID       : "); printf("%d\n", p->pasien.id);
    printBold("🧑‍⚕️ Dokter   : "); printKuningBold(dokter_login->username); printf("\n");
    printBold("🏥 Ruangan  : "); printKuningBold(ruang->id); printf("\n");
    printBold("🦠 Diagnosis: "); printKuningBold(dp->penyakit_terdiagnosis); printf("\n");

    printBold("\n📋 Resep Obat yang Diberikan:\n");
    for (int i = 0; i < dp->jumlah_resep; i++) {
        printBold("  - ");
        printKuningBold(dp->resep_obat[i]);
        printf("\n");
    }
    printBold("───────────────────────────────────────\n");

    printBold("\nResep telah diberikan kepada ");
    printKuningBold(p->pasien.username);
    printf(".\n");
}