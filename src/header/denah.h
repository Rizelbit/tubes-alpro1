#ifndef DENAH_H
#define DENAH_H

#include <stdio.h>
#include <stdbool.h>

#define MAX_BARIS 10
#define MAX_KOLOM 10
#define MAX_PASIEN 10


// 2. Baru include queue.h, yang butuh Pasien
#include "queue.h"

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
    Pasien pasien[MAX_PASIEN];
    Queue antrian; 
} Ruangan;

typedef struct {
    Ruangan matrix[MAX_BARIS][MAX_KOLOM];
    int baris;
    int kolom;
} Denah;

void init_denah(Denah *denah, const char *config_path);
void tampilkan_denah(const Denah *denah);
void lihat_semua_antrian(const Denah *denah);
void tampilkan_detail_ruangan(const Denah *denah, const char *id_ruangan);
void free_denah(Denah *denah);

#endif
