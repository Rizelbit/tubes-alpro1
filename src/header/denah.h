#ifndef DENAH_H
#define DENAH_H

#include <stdio.h>
#include <stdbool.h>
#include "queueLL.h"
#include "user.h"

#define MAX_BARIS 10
#define MAX_KOLOM 10
#define MAX_PASIEN 10

// 3. Lanjut definisi lainnya
typedef struct {
    int id;
    char nama[100];
} Dokter;

typedef struct {
    char id[10];
    int kapasitas;
    int jumlah_pasien;
    bool is_terisi;
    Dokter dokter;
    PasienNode pasien[MAX_PASIEN];
    QueueLL antrian;
} Ruangan;

typedef struct {
    Ruangan matrix[MAX_BARIS][MAX_KOLOM];
    int baris;
    int kolom;
} Denah;

void save_config(const char *filename, Denah *denah);
void load_config(const char *filename, Denah *denah, UserList *users);
void tampilkan_denah(const Denah *denah);
void lihat_semua_antrian(const Denah *denah);
void tampilkan_detail_ruangan(const Denah *denah, const char *id_ruangan);
void free_denah(Denah *denah);

void ubah_denah(Denah *denah, UserList *user_list, int new_baris, int new_kolom);
void pindah_dokter(Denah *denah, UserList *user_list, const char *ruangan_asal_id, const char *ruangan_tujuan_id);

#endif
