#ifndef PENGOBATAN_H
#define PENGOBATAN_H

#include "denah.h"
#include "diagnosis.h"
#include "user.h"

#define MAX_NAMA 100

typedef struct ObatNode {
    int obat_id;
    char nama_obat[MAX_NAMA];
    int urutan_minum;
    struct ObatNode *next;
} ObatNode;

typedef struct {
    ObatNode *head;
    int size;
} ObatList;

typedef struct MapPenyakitEntry {
    int penyakit_id;
    char nama_penyakit[MAX_NAMA];
    ObatList obat_list;
    struct MapPenyakitEntry *next;
} MapPenyakitEntry;

typedef struct {
    MapPenyakitEntry *head;
    int size;
} MapPenyakit;

typedef struct {
    char nama[50];
    char penyakit[50];
    int sudah_diagnosis;
    int sudah_minum_semua_obat;
    char obat_diminum[10][50];
    int jumlah_obat_diminum;
    ObatNode *resep_obat;
} PasienPengobatan;

// Inisialisasi map penyakit
void init_map_penyakit(MapPenyakit *map);

// Tambah penyakit baru ke map
MapPenyakitEntry* add_penyakit(MapPenyakit *map, int penyakit_id, const char *nama_penyakit);

// Cari penyakit berdasarkan id
MapPenyakitEntry* find_penyakit_by_id(MapPenyakit *map, int penyakit_id);

// Tambah obat ke penyakit
void add_obat_ke_penyakit(MapPenyakitEntry *penyakit, int obat_id, const char *nama_obat);
void add_obat_ke_penyakit_terurut(MapPenyakitEntry *penyakit, int obat_id, const char *nama_obat, int urutan_minum);

// Bebaskan memori map penyakit dan obatnya
void free_map_penyakit(MapPenyakit *map);

// Load data dari csv
void load_data_pengobatan(const char *penyakit_csv, const char *obat_csv, const char *obat_penyakit_csv, MapPenyakit *map);

// Fitur utama
void fitur_ngobatin_dokter(User *dokter_login, Denah *denah, UserList *user_list, DiagnosaList *diag_list, MapPenyakit *map);
void fitur_pulangdok(User *pasien_login, DiagnosaList *diag_list, UserList *user_list, Denah *denah_param);

// Helper pasien
MapPenyakitEntry* cari_penyakit_berdasar_nama(MapPenyakit *map, const char *nama_penyakit);

extern PasienPengobatan pasien_aktif;
extern MapPenyakit map_pengobatan;

#endif
