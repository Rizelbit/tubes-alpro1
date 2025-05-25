#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/pengobatan.h"
#include "header/utils.h"
#include "header/denah.h"
#include "header/user.h"
#include "header/diagnosis.h"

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

    // Load obat.csv
    FILE *fobat = fopen(obat_csv, "r");
    if (!fobat) {
        printf("Gagal buka file %s\n", obat_csv);
        return;
    }
    char line[256];
    fgets(line, sizeof(line), fobat); 
    while (fgets(line, sizeof(line), fobat)) {
        int id;
        char nama[MAX_NAMA];
        if (sscanf(line, "%d,%99[^\n]", &id, nama) == 2) {
            add_obat_map(&obat_map, id, nama);
        }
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
        int id;
        char nama[MAX_NAMA];
        if (sscanf(line, "%d,%99[^,]", &id, nama) == 2) {
            add_penyakit(map, id, nama);
        }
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
        int obat_id, penyakit_id, urutan;
        if (sscanf(line, "%d,%d,%d", &obat_id, &penyakit_id, &urutan) == 3) {
            MapPenyakitEntry *penyakit = find_penyakit_by_id(map, penyakit_id);
            if (penyakit) {
                const char *nama_obat = get_nama_obat(&obat_map, obat_id);
                if (nama_obat) {
                    add_obat_ke_penyakit(penyakit, obat_id, nama_obat);
                }
            }
        }
    }
    fclose(fop);

    free_obat_map(&obat_map);
}

void fitur_ngobatin(PasienPengobatan *pasien, MapPenyakit *map) {
    printf("\n=== NGOBATIN ===\n");
    printf("Dokter sedang mengobati pasien %s!\n\n", pasien->nama);

    if (pasien->sudah_diagnosis == 0 || strlen(pasien->penyakit) == 0) {
        printf("Pasien tidak memiliki penyakit!\nPasien belum di diagnosis!\n");
        return;
    }

    MapPenyakitEntry *curr = map->head;
    MapPenyakitEntry *penyakit_map = NULL;
    while (curr) {
        if (strcasecmp(curr->nama_penyakit, pasien->penyakit) == 0) {
            penyakit_map = curr;
            break;
        }
        curr = curr->next;
    }

    if (!penyakit_map || penyakit_map->obat_list.head == NULL) {
        printf("Obat untuk penyakit %s tidak ditemukan!\n", pasien->penyakit);
        return;
    }

    printf("Pasien memiliki penyakit: %s\n", pasien->penyakit);
    printf("Obat yang harus diberikan secara berurutan:\n");

    ObatNode *o = penyakit_map->obat_list.head;
    int idx = 1;
    while (o) {
        printf("  %d. %s\n", idx++, o->nama_obat);
        o = o->next;
    }

    pasien->resep_obat = penyakit_map->obat_list.head;
}

// Validasi urutan obat yang diminum pasien sesuai resep
static int validasi_urutan_obat(PasienPengobatan *pasien) {
    ObatNode *resep = pasien->resep_obat;
    int i = 0;

    while (resep && i < pasien->jumlah_obat_diminum) {
        if (strcasecmp(resep->nama_obat, pasien->obat_diminum[i]) != 0) {
            return 0;
        }
        resep = resep->next;
        i++;
    }

    if (resep != NULL || i < pasien->jumlah_obat_diminum) {
        return 0;
    }

    return 1;
}

void fitur_pulangdok(PasienPengobatan *pasien) {
    printf("\n=== PULANGDOK ===\n");
    printf("Dokter sedang memeriksa keadaanmu...\n\n");

    if (pasien->sudah_diagnosis == 0) {
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    if (pasien->sudah_minum_semua_obat == 0) {
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        return;
    }

    if (!validasi_urutan_obat(pasien)) {
        printf("Maaf, tapi kamu masih belum bisa pulang!\n\n");
        printf("Urutan peminuman obat yang diharapkan:\n");
        ObatNode *o = pasien->resep_obat;
        while (o) {
            printf("%s -> ", o->nama_obat);
            o = o->next;
        }
        printf("\n");

        printf("Urutan obat yang kamu minum\n");
        for (int i = 0; i < pasien->jumlah_obat_diminum; i++) {
            printf("%s -> ", pasien->obat_diminum[i]);
        }
        printf("\n");

        printf("Silahkan kunjungi dokter untuk meminta penawar yang sesuai!\n");
        return;
    }

    printf("Selamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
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

    Pasien *p = &ruang->pasien[0];
    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, p->id);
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
        strcpy(dp->resep_obat[dp->jumlah_resep++], o->nama_obat);
        o = o->next;
    }

    dp->jumlah_diminu = 0;
}
