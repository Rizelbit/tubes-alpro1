#ifndef DENAH_H
#define DENAH_H

#include <stdio.h>
#include <stdbool.h>

#define MAX_BARIS 10
#define MAX_KOLOM 10
#define MAX_PASIEN 10

typedef struct {
    int id;
    char nama[50];
} Dokter;

typedef struct {
    int id;
    char nama[50];
} Pasien;

typedef struct {
    char id[10];
    int kapasitas;
    Dokter dokter;
    Pasien pasien[MAX_PASIEN];
    int jumlah_pasien;
    Pasien antrian[MAX_PASIEN];
    int jumlah_antrian;
    bool is_terisi;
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
