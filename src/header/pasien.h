#ifndef PASIEN_H
#define PASIEN_H

#include "diagnosis.h"      
#include "pengobatan.h"
#include "denah.h"   

void daftar_checkup(User *pasien, Denah *denah);

// Update struct PasienPengobatan dari data User dan DiagnosaList
void update_pasien_aktif_from_user(PasienPengobatan *pasien, User *user, DiagnosaList *diagnosaList);

// Tambah nama obat yang diminum pasien ke pasien->obat_diminum[]
void pasien_tambah_obat_diminum(PasienPengobatan *pasien, const char *nama_obat);

// MARK bahwa pasien sudah selesai minum obat
void pasien_tandai_selesai_minum(PasienPengobatan *pasien);

#endif
