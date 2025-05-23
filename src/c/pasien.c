#include <string.h>
#include "header/pasien.h"

void update_pasien_aktif_from_user(PasienPengobatan *pasien, User *user, DiagnosaList *diagnosaList) {
    strcpy(pasien->nama, user->username);

    DiagnosaPasien *d = findDiagnosaByUserId(diagnosaList, user->id);
    if (d != NULL) {
        strcpy(pasien->penyakit, d->penyakit_terdiagnosis);
        pasien->sudah_diagnosis = (d->penyakit_terdiagnosis[0] != '\0') ? 1 : 0;
        pasien->sudah_minum_semua_obat = 0;
        pasien->jumlah_obat_diminum = 0;
        pasien->resep_obat = NULL;
    } else {
        pasien->sudah_diagnosis = 0;
        pasien->penyakit[0] = '\0';
        pasien->sudah_minum_semua_obat = 0;
        pasien->jumlah_obat_diminum = 0;
        pasien->resep_obat = NULL;
    }
}

void pasien_tambah_obat_diminum(PasienPengobatan *pasien, const char *nama_obat) {
    if (pasien->jumlah_obat_diminum < 10) {
        strcpy(pasien->obat_diminum[pasien->jumlah_obat_diminum], nama_obat);
        pasien->jumlah_obat_diminum++;
    }
}

void pasien_tandai_selesai_minum(PasienPengobatan *pasien) {
    pasien->sudah_minum_semua_obat = 1;
}
