#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/pengobatan.h"
#include "header/utils.h"
#include "header/user.h"
#include "header/diagnosis.h"
#include "header/denah.h"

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
        printf("Gagal buka file %s\n", obat_csv);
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
        printf("Gagal buka file %s\n", penyakit_csv);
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
        printf("Gagal buka file %s\n", obat_penyakit_csv);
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
    printf("\n=== PULANGDOK ===\n");
    printf("Dokter sedang memeriksa keadaanmu...\n\n");

    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, pasien_login->id);

    if (!dp) {
        printf("Data diagnosis Anda tidak ditemukan.\n");
        return;
    }

    if (strlen(dp->penyakit_terdiagnosis) == 0) {
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    if (dp->jumlah_resep == 0) {
        printf("Kamu belum memiliki resep obat dari dokter.\n");
        return;
    }

    if (dp->jumlah_diminu == 0) {
        printf("Kamu belum minum obat apapun, minum semuanya dulu yukk!\n");
        return;
    }

    if (dp->jumlah_diminu < dp->jumlah_resep) {
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        printf("Obat yang belum diminum:\n");
        for (int i = 0; i < dp->jumlah_resep; i++) {
            bool sudah_diminum = false;
            for (int j = 0; j < dp->jumlah_diminu; j++) {
                if (check_case(dp->resep_obat[i], dp->obat_diminu[j])) {
                    sudah_diminum = true;
                    break;
                }
            }
            if (!sudah_diminum) {
                printf("- %s\n", dp->resep_obat[i]);
            }
        }
        return;
    }

    if (!validasi_urutan_obat(dp)) {
        printf("Maaf, tapi kamu masih belum bisa pulang!\n\n");
        printf("Urutan peminuman obat yang diharapkan:\n");
        for (int i = 0; i < dp->jumlah_resep; i++) {
            if (i > 0) printf(" -> ");
            printf("%s", dp->resep_obat[i]);
        }
        printf("\n\n");
        
        printf("Urutan obat yang kamu minum:\n");
        for (int i = 0; i < dp->jumlah_diminu; i++) {
            if (i > 0) printf(" -> ");
            printf("%s", dp->obat_diminu[i]);
        }
        printf("\n\n");
        
        printf("Silahkan kunjungi dokter untuk meminta penawar yang sesuai!\n");
        return;
    }

    printf("Selamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");

    strcpy(pasien_login->riwayat_penyakit, dp->penyakit_terdiagnosis);

    dp->penyakit_terdiagnosis[0] = '\0';
    dp->jumlah_resep = 0;
    dp->jumlah_diminu = 0;
    for (int i = 0; i < MAX_OBAT_PER_PASIEN; i++) {
        dp->resep_obat[i][0] = '\0';
        dp->obat_diminu[i][0] = '\0';
    }

    Ruangan *ruangan_pasien_saat_ini = NULL;
    for (int i = 0; i < denah_param->baris; i++) {
        for (int j = 0; j < denah_param->kolom; j++) {
            Ruangan *r = &denah_param->matrix[i][j];
            for (int k = 0; k < r->jumlah_pasien; k++) {
                if (r->pasien[k].pasien.id == pasien_login->id) {
                    for (int l = k; l < r->jumlah_pasien - 1; l++) {
                        r->pasien[l] = r->pasien[l+1];
                    }
                    memset(&r->pasien[r->jumlah_pasien - 1], 0, sizeof(PasienNode));
                    r->jumlah_pasien--;
                    ruangan_pasien_saat_ini = r;
                    break;
                }
            }
            if (ruangan_pasien_saat_ini) break;

            if (!ruangan_pasien_saat_ini) {
                PasienNode *curr = r->antrian.head;
                PasienNode *prev = NULL;
                while (curr) {
                    if (curr->pasien.id == pasien_login->id) {
                        if (prev) {
                            prev->next = curr->next;
                            if (curr == r->antrian.tail) r->antrian.tail = prev;
                        } else {
                            r->antrian.head = curr->next;
                            if (r->antrian.head == NULL) r->antrian.tail = NULL;
                        }
                        free(curr);
                        r->antrian.length--;
                        ruangan_pasien_saat_ini = r;
                        break;
                    }
                    prev = curr;
                    curr = curr->next;
                }
            }   
            if (ruangan_pasien_saat_ini) break;
        }
        if (ruangan_pasien_saat_ini) break;
    }
    if (ruangan_pasien_saat_ini && !isEmptyLL(&ruangan_pasien_saat_ini->antrian) && ruangan_pasien_saat_ini->jumlah_pasien < ruangan_pasien_saat_ini->kapasitas) {
        PasienNode temp_pasien_node;
        dequeue(&ruangan_pasien_saat_ini->antrian, &temp_pasien_node);
        ruangan_pasien_saat_ini->pasien[ruangan_pasien_saat_ini->jumlah_pasien] = temp_pasien_node;
        ruangan_pasien_saat_ini->jumlah_pasien++;
        printf("Pasien %s dari antrian telah masuk ke ruang perawatan %s.\n", temp_pasien_node.pasien.username, ruangan_pasien_saat_ini->id);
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
    printf("\n=== NGOBATIN ===\n");

    Ruangan *ruang = cari_ruangan_dokter(denah, dokter_login->id);
    if (!ruang) {
        printf("\nDOKTER BELUM ASSIGNED KE RUANGAN MANA PUN!\n");
        return;
    }
    if (ruang->jumlah_pasien == 0) {
        printf("TIDAK ADA PASIEN DI RUANGAN UNTUK DIOBATI!\n");
        return;
    }

    PasienNode *p = &ruang->pasien[0];
    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, p->pasien.id);
    if (!dp || strlen(dp->penyakit_terdiagnosis) == 0) {
        printf("Pasien tidak memiliki penyakit!\nPasien belum di diagnosis!\n");
        return;
    }

    MapPenyakitEntry *penyakit_map = cari_penyakit_berdasar_nama(map, dp->penyakit_terdiagnosis);
    if (!penyakit_map || penyakit_map->obat_list.head == NULL) {
        printf("Obat untuk penyakit %s tidak ditemukan!\n", dp->penyakit_terdiagnosis);
        return;
    }

    printf("Pasien memiliki penyakit: %s\n", dp->penyakit_terdiagnosis);
    printf("Obat yang harus diberikan secara berurutan:\n");

    ObatNode *o = penyakit_map->obat_list.head;
    int idx = 1;
    dp->jumlah_resep = 0;

    while (o && dp->jumlah_resep < MAX_OBAT_PER_PASIEN) {
        printf("  %d. %s\n", idx++, o->nama_obat);

        char clean_nama_obat[MAX_FIELD_LENGTH];
        strncpy(clean_nama_obat, o->nama_obat, MAX_FIELD_LENGTH - 1);
        clean_nama_obat[MAX_FIELD_LENGTH - 1] = '\0';
        strip_newline(clean_nama_obat);
        trim(clean_nama_obat);

        memset(dp->resep_obat[dp->jumlah_resep], 0, sizeof(dp->resep_obat[dp->jumlah_resep]));
        strncpy(dp->resep_obat[dp->jumlah_resep], clean_nama_obat, sizeof(dp->resep_obat[0]) - 1);
        dp->resep_obat[dp->jumlah_resep][sizeof(dp->resep_obat[0]) - 1] = '\0';
        dp->jumlah_resep++;

        o = o->next;
    }

    printf("\nResep obat telah diberikan kepada %s.\n", p->pasien.username);
}