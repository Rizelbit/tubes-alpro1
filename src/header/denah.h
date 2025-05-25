#ifndef DENAH_H
#define DENAH_H

#include <stdio.h>
#include <stdbool.h>
#include "user.h"
#include "queue.h"

#define MAX_BARIS 10
#define MAX_KOLOM 10
#define MAX_PASIEN 10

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
    Pasien pasien[MAX_PASIEN];
    Queue antrian; 
} Ruangan;

typedef struct {
    Ruangan matrix[MAX_BARIS][MAX_KOLOM];
    int baris;
    int kolom;
    int kapasitas_ruangan;
    int kapasitas_antrian;
} Denah;

void init_denah(Denah *denah, const char *config_path, UserList *user_list);
void tampilkan_denah(const Denah *denah);
void lihat_semua_antrian(const Denah *denah);
void tampilkan_detail_ruangan(const Denah *denah, const char *id_ruangan);
void free_denah(Denah *denah);

#endif