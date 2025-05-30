#ifndef DIANGNOSIS_H
#define DIANGNOSIS_H

#include <stdbool.h>
#include "user.h"
#include "queueLL.h"
#include "denah.h"

#define MAX_OBAT_PER_PASIEN 10
#define MAX_PENYAKIT 50
#define MAX_KRITERIA 10

typedef struct {
    char nama_penyakit[MAX_FIELD_LENGTH];
    char nama_kriteria[MAX_KRITERIA][MAX_FIELD_LENGTH];
    float batas_bawah[MAX_KRITERIA];
    float batas_atas[MAX_KRITERIA];
    int jumlah_kriteria;
} Penyakit;

typedef struct {
    Penyakit data[MAX_PENYAKIT];
    int size;
} PenyakitList;

typedef struct {
    int user_id;
    char penyakit_terdiagnosis[MAX_FIELD_LENGTH];
    char resep_obat[MAX_OBAT_PER_PASIEN][MAX_FIELD_LENGTH];
    int jumlah_resep;
    char obat_diminu[MAX_OBAT_PER_PASIEN][MAX_FIELD_LENGTH];
    int jumlah_diminu;
} DiagnosaPasien;

typedef struct {
    DiagnosaPasien data[MAX_USERS];
    int size;
} DiagnosaList;

void CreateDiagnosaList(DiagnosaList *list);
DiagnosaPasien* findDiagnosaByUserId(DiagnosaList *list, int user_id);
void addDiagnosaPasien(DiagnosaList *list, int user_id);

void CreatePenyakitList(PenyakitList *list);
int parsePenyakitCSV(PenyakitList *list, const char *filename);

bool cek_kondisi_pasien_terpenuhi(Penyakit *p, User *pasien);
void diagnosis_pasien(User *pasien, DiagnosaPasien *diagnosa, PenyakitList *list);
void geser_pasien_dalam_ruangan(Ruangan *r);
void fitur_diagnosis(User *dokter_login, Denah *denah, UserList *user_list, DiagnosaList *diag_list, PenyakitList *penyakit_list);

#endif